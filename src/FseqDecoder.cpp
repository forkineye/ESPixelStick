/*
* FseqDecoder.cpp - Low RAM decoder for FSEQ V2 compressed files
*
* Project: ESPixelStick - An ESP8266 / ESP32 and E1.31 based pixel driver
* Copyright (c) 2026 Joshua Kriegshauser, Shelby Merrick
* http://www.forkineye.com
*
*  This program is provided free for you to use in any way that you wish,
*  subject to the laws and regulations where you are using it.  Due diligence
*  is strongly suggested before using this code.  Please give credit where due.
*
*  The Author makes no warranty of any kind, express or implied, with regard
*  to this program or the documentation contained in this document.  The
*  Author shall not be liable in any event for incidental or consequential
*  damages in connection with, or arising out of, the furnishing, performance
*  or use of these programs.
*
*   Three parts:
*   - The card model: one sector caches on the compressed file, and the output
*     sink whose own data is the match history.
*   - Inflate for zlib streams (RFC 1950 / 1951), after zlib's contrib/puff:
*     canonical Huffman decoding from count and symbol arrays.
*   - A zstd decoder (RFC 8878) that decodes the literals and the sequences of a
*     block on demand, each through its own backward bit reader, instead of
*     loading the block. No dictionaries. The optional frame checksum is skipped.
*
*   Errors leave through one non local exit (longjmp) to FseqDecoderRun, which
*   releases everything. Nothing between the two owns a resource.
*/

#include "FseqDecoder.hpp"
#include <setjmp.h>
#include <string.h>

#ifdef ARDUINO_ARCH_ESP8266
#   include <pgmspace.h>
#   define FSQ_ROM              PROGMEM
#   define FSQ_ROM8(a, i)       pgm_read_byte (&(a)[i])
#   define FSQ_ROM16(a, i)      pgm_read_word (&(a)[i])
#   define FSQ_ROM32(a, i)      pgm_read_dword (&(a)[i])
#else // the tables are in flash already on the ESP32, and on a PC it makes no difference
#   define FSQ_ROM
#   define FSQ_ROM8(a, i)       ((a)[i])
#   define FSQ_ROM16(a, i)      ((a)[i])
#   define FSQ_ROM32(a, i)      ((a)[i])
#endif // def ARDUINO_ARCH_ESP8266

namespace
{
struct Reader_t
{
    c_FseqDecoderIo *    io;
    FseqDecoderStats_t * st;
    uint8_t *            buf;
    uint32_t             size;
    uint32_t             first, count; // sectors held
    uint32_t             floorSector;  // a backward load does not reach below this sector (start of the stream being read)
    uint8_t              nsec;         // sectors per load
    bool                 backward;     // load the sectors before the one asked for, not after
};

struct HistSlot_t
{
    uint32_t first, count, age;
};

struct Sink_t
{
    c_FseqDecoderIo *    io;
    FseqDecoderStats_t * st;
    uint8_t *            seg[4]; // the ring, in equal segments
    uint8_t *            hbuf;   // nslots x hsec sectors
    uint32_t             rsize, mask, segMask;
    uint32_t             total, flushed, frameBase, limit;
    uint32_t             adlerA, adlerB, adlerN;
    uint32_t             clock;
    HistSlot_t           slots[4];
    uint8_t              segShift;
    uint8_t              nslots, hsec, hcur;
    bool                 adlerOn;
};

struct State_t
{
    jmp_buf  env;
    Reader_t hdr, lit, seq;
    Sink_t   out;
    void *   tables;
    int      failCode;
};

State_t * pState = nullptr;

#if defined(__GNUC__)
void Fail (int Code) __attribute__ ((noreturn));
#else
__declspec (noreturn) void Fail (int Code);
#endif
void Fail (int Code)
{
    pState->failCode = Code;
    longjmp (pState->env, 1);
}
#define DAMAGED() Fail (__LINE__)
// fewer than n bytes between p and end. p may already be past end (a header that runs off its block), so the
// subtraction alone is not enough: it would wrap around and pass.
#define NEED(p, end, n) \
    do \
    { \
        if (((p) > (end)) || (uint32_t ((end) - (p)) < uint32_t (n))) { DAMAGED (); } \
    } while (false)

//-----------------------------------------------------------------------------
void ReaderLoad (Reader_t & r, uint32_t s)
{
    uint32_t last  = (r.size - 1) >> 9;
    uint32_t start = s;
    uint32_t cnt;
    if (r.backward)
    {
        start = (s + 1 >= r.nsec) ? s + 1 - r.nsec : 0;
        if ((start < r.floorSector) && (r.floorSector <= s)) { start = r.floorSector; }
        cnt = s - start + 1;
    }
    else
    {
        cnt = last - s + 1;
        if (cnt > r.nsec) { cnt = r.nsec; }
    }
    if (!r.io->ReadInput (start, cnt, r.buf)) { Fail (FSEQ_DECODER_IO_ERROR); }
    r.first = start;
    r.count = cnt;
    r.st->inReads++;
    r.st->inSectors += cnt;
} // ReaderLoad

//-----------------------------------------------------------------------------
inline uint8_t At (Reader_t & r, uint32_t pos)
{
    uint8_t Response = 0;
    if (pos < r.size)
    {
        uint32_t s = pos >> 9;
        if (s - r.first >= r.count) { ReaderLoad (r, s); }
        Response = r.buf[pos - (r.first << 9)];
    }
    return Response;
} // At

//-----------------------------------------------------------------------------
void SinkFlush (Sink_t & o)
{
    uint32_t n = o.total - o.flushed;
    if (n)
    {
        // a flush always starts at a segment boundary and never spans two
        if (!o.io->WriteOutput (o.flushed, o.seg[(o.flushed & o.mask) >> o.segShift], n)) { Fail (FSEQ_DECODER_IO_ERROR); }
        o.flushed = o.total;
        o.st->chunkWrites++;
    }
} // SinkFlush

//-----------------------------------------------------------------------------
inline void Put (Sink_t & o, uint8_t b)
{
    if (o.total >= o.limit) { DAMAGED (); } // more output than the header announced
    o.seg[(o.total & o.mask) >> o.segShift][o.total & o.segMask] = b;
    if (o.adlerOn)
    {
        o.adlerA += b;
        o.adlerB += o.adlerA;
        if (++o.adlerN == 5552)
        {
            o.adlerA %= 65521u;
            o.adlerB %= 65521u;
            o.adlerN = 0;
        }
    }
    if (((++o.total) & o.segMask) == 0) { SinkFlush (o); }
} // Put

//-----------------------------------------------------------------------------
inline void Literal (Sink_t & o, uint8_t b)
{
    o.st->literalBytes++;
    Put (o, b);
} // Literal

//-----------------------------------------------------------------------------
// a byte of the output that is on the card already (further back than the ring)
uint8_t HistLoad (Sink_t & o, uint32_t pos)
{
    uint32_t s    = pos >> 9;
    uint8_t  slot = o.nslots;
    for (uint8_t i = 0; (i < o.nslots) && (slot == o.nslots); i++)
    {
        if (s - o.slots[i].first < o.slots[i].count) { slot = i; }
    }
    if (slot == o.nslots)
    {
        // not cached: replace the slot that was used longest ago
        slot = 0;
        for (uint8_t i = 1; i < o.nslots; i++)
        {
            if (o.slots[i].age < o.slots[slot].age) { slot = i; }
        }
        uint32_t cnt = (o.flushed >> 9) - s; // whole sectors written so far, from s on
        if (cnt > o.hsec) { cnt = o.hsec; }
        if (cnt == 0) { DAMAGED (); }
        if (!o.io->ReadOutput (s, cnt, o.hbuf + (uint32_t (slot) * o.hsec << 9))) { Fail (FSEQ_DECODER_IO_ERROR); }
        o.slots[slot].first = s;
        o.slots[slot].count = cnt;
        o.st->histReads++;
        o.st->histSectors += cnt;
    }
    o.hcur            = slot;
    o.slots[slot].age = ++o.clock;
    return o.hbuf[(uint32_t (slot) * o.hsec << 9) + (pos - (o.slots[slot].first << 9))];
} // HistLoad

//-----------------------------------------------------------------------------
inline uint8_t HistAt (Sink_t & o, uint32_t pos)
{
    uint8_t            Response;
    const HistSlot_t & c = o.slots[o.hcur];
    uint32_t           s = pos >> 9;
    if (s - c.first < c.count)
    {
        Response = o.hbuf[(uint32_t (o.hcur) * o.hsec << 9) + (pos - (c.first << 9))];
    }
    else
    {
        Response = HistLoad (o, pos);
    }
    return Response;
} // HistAt

//-----------------------------------------------------------------------------
void Match (Sink_t & o, uint32_t dist, uint32_t len)
{
    if ((dist == 0) || (dist > o.total - o.frameBase)) { DAMAGED (); }
    o.st->matches++;
    o.st->matchBytes += len;
    if (dist <= o.rsize)
    {
        for (uint32_t i = 0; i < len; i++)
        {
            uint32_t at = o.total - dist;
            uint8_t  b  = o.seg[(at & o.mask) >> o.segShift][at & o.segMask];
            Put (o, b);
        }
    }
    else
    {
        o.st->matchesFar++;
        for (uint32_t i = 0; i < len; i++) { Put (o, HistAt (o, o.total - dist)); }
    }
} // Match

//-----------------------------------------------------------------------------
inline int HighBit (uint32_t v)
{
    int n = -1;
    while (v) { v >>= 1; n++; }
    return n;
} // HighBit

//-----------------------------------------------------------------------------
// inflate (zlib streams)
//-----------------------------------------------------------------------------
struct FwdBits_t
{
    Reader_t * r;
    uint32_t   pos;
    uint32_t   end;
    uint32_t   buf;
    int        cnt;
};

struct Huff_t
{
    uint16_t * count;  // symbols per code length, [0..15]
    uint16_t * symbol; // symbols in canonical order
};

struct InflateTables_t
{
    uint16_t lcount[16], lsymbol[288], dcount[16], dsymbol[30];
    uint16_t lengths[320];
};

//-----------------------------------------------------------------------------
int Bits (FwdBits_t & s, int need)
{
    uint32_t val = s.buf;
    while (s.cnt < need)
    {
        if (s.pos >= s.end) { DAMAGED (); }
        val |= uint32_t (At (*s.r, s.pos++)) << s.cnt;
        s.cnt += 8;
    }
    s.buf = val >> need;
    s.cnt -= need;
    return int (val & ((1u << need) - 1));
} // Bits

//-----------------------------------------------------------------------------
int HuffDecode (FwdBits_t & s, const Huff_t & h)
{
    int Response = -1;
    int code = 0, first = 0, index = 0;
    for (int len = 1; (len <= 15) && (Response < 0); len++)
    {
        code |= Bits (s, 1);
        int count = h.count[len];
        if (code - count < first)
        {
            Response = h.symbol[index + (code - first)];
        }
        else
        {
            index += count;
            first += count;
            first <<= 1;
            code <<= 1;
        }
    }
    if (Response < 0) { DAMAGED (); }
    return Response;
} // HuffDecode

//-----------------------------------------------------------------------------
// returns 0 for a complete code, negative for an over subscribed one, positive for an incomplete one
int HuffConstruct (Huff_t & h, const uint16_t * length, int n)
{
    int      left = 0;
    uint16_t offs[16];
    for (int len = 0; len <= 15; len++) { h.count[len] = 0; }
    for (int symbol = 0; symbol < n; symbol++) { h.count[length[symbol]]++; }
    if (h.count[0] != n)
    {
        left = 1;
        for (int len = 1; (len <= 15) && (left >= 0); len++)
        {
            left <<= 1;
            left -= h.count[len];
        }
        if (left >= 0)
        {
            offs[1] = 0;
            for (int len = 1; len < 15; len++) { offs[len + 1] = uint16_t (offs[len] + h.count[len]); }
            for (int symbol = 0; symbol < n; symbol++)
            {
                if (length[symbol] != 0) { h.symbol[offs[length[symbol]]++] = uint16_t (symbol); }
            }
        }
    }
    return left;
} // HuffConstruct

const uint16_t LBase[29] FSQ_ROM = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
const uint8_t  LExt[29] FSQ_ROM  = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
const uint16_t DBase[30] FSQ_ROM = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
const uint8_t  DExt[30] FSQ_ROM  = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
const uint8_t  CodeOrder[19] FSQ_ROM = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};

//-----------------------------------------------------------------------------
void InflateCodes (FwdBits_t & s, Sink_t & out, const Huff_t & lencode, const Huff_t & distcode)
{
    bool Done = false;
    while (!Done)
    {
        int symbol = HuffDecode (s, lencode);
        if (symbol < 256)
        {
            Literal (out, uint8_t (symbol));
        }
        else if (symbol == 256)
        {
            Done = true;
        }
        else
        {
            symbol -= 257;
            if (symbol >= 29) { DAMAGED (); }
            uint32_t len = FSQ_ROM16 (LBase, symbol) + uint32_t (Bits (s, FSQ_ROM8 (LExt, symbol)));
            int      ds  = HuffDecode (s, distcode);
            if (ds >= 30) { DAMAGED (); }
            uint32_t dist = FSQ_ROM16 (DBase, ds) + uint32_t (Bits (s, FSQ_ROM8 (DExt, ds)));
            Match (out, dist, len);
        }
    }
} // InflateCodes

//-----------------------------------------------------------------------------
// every zlib stream in [pos, pos + len)
void InflateZlibRegion (State_t & S, InflateTables_t & t, uint32_t pos, uint32_t len)
{
    Reader_t & in  = S.hdr;
    Sink_t &   out = S.out;
    uint32_t   end = pos + len;
    Huff_t     lencode{t.lcount, t.lsymbol};
    Huff_t     distcode{t.dcount, t.dsymbol};
    while (pos < end)
    {
        if (end - pos < 6) { DAMAGED (); }
        uint8_t cmf = At (in, pos), flg = At (in, pos + 1);
        if (((cmf & 0x0F) != 8) || (((uint32_t (cmf) << 8) | flg) % 31 != 0) || (flg & 0x20)) { DAMAGED (); }
        out.st->frames++;
        out.frameBase = out.total;
        out.adlerA    = 1;
        out.adlerB    = 0;
        out.adlerN    = 0;
        out.adlerOn   = true;
        FwdBits_t s{&in, pos + 2, end, 0, 0};
        int       last;
        do
        {
            last     = Bits (s, 1);
            int type = Bits (s, 2);
            if (type == 0)
            {
                // stored
                s.buf = 0;
                s.cnt = 0;
                if (s.end - s.pos < 4) { DAMAGED (); }
                uint32_t n  = At (in, s.pos) | (uint32_t (At (in, s.pos + 1)) << 8);
                uint32_t nn = At (in, s.pos + 2) | (uint32_t (At (in, s.pos + 3)) << 8);
                s.pos += 4;
                if ((n ^ 0xFFFFu) != nn) { DAMAGED (); }
                if (s.end - s.pos < n) { DAMAGED (); }
                for (uint32_t i = 0; i < n; i++) { Literal (out, At (in, s.pos++)); }
            }
            else if (type == 1)
            {
                // fixed codes
                int symbol = 0;
                for (; symbol < 144; symbol++) { t.lengths[symbol] = 8; }
                for (; symbol < 256; symbol++) { t.lengths[symbol] = 9; }
                for (; symbol < 280; symbol++) { t.lengths[symbol] = 7; }
                for (; symbol < 288; symbol++) { t.lengths[symbol] = 8; }
                HuffConstruct (lencode, t.lengths, 288);
                for (symbol = 0; symbol < 30; symbol++) { t.lengths[symbol] = 5; }
                HuffConstruct (distcode, t.lengths, 30);
                InflateCodes (s, out, lencode, distcode);
            }
            else if (type == 2)
            {
                // dynamic codes
                int nlen  = Bits (s, 5) + 257;
                int ndist = Bits (s, 5) + 1;
                int ncode = Bits (s, 4) + 4;
                if ((nlen > 286) || (ndist > 30)) { DAMAGED (); }
                int index = 0;
                for (; index < ncode; index++) { t.lengths[FSQ_ROM8 (CodeOrder, index)] = uint16_t (Bits (s, 3)); }
                for (; index < 19; index++) { t.lengths[FSQ_ROM8 (CodeOrder, index)] = 0; }
                if (HuffConstruct (lencode, t.lengths, 19) != 0) { DAMAGED (); }
                index = 0;
                while (index < nlen + ndist)
                {
                    int symbol = HuffDecode (s, lencode);
                    if (symbol < 16)
                    {
                        t.lengths[index++] = uint16_t (symbol);
                    }
                    else
                    {
                        int      repeat;
                        uint16_t lenv = 0;
                        if (symbol == 16)
                        {
                            if (index == 0) { DAMAGED (); }
                            lenv   = t.lengths[index - 1];
                            repeat = 3 + Bits (s, 2);
                        }
                        else if (symbol == 17)
                        {
                            repeat = 3 + Bits (s, 3);
                        }
                        else
                        {
                            repeat = 11 + Bits (s, 7);
                        }
                        if (index + repeat > nlen + ndist) { DAMAGED (); }
                        while (repeat--) { t.lengths[index++] = lenv; }
                    }
                }
                if (t.lengths[256] == 0) { DAMAGED (); }
                int err = HuffConstruct (lencode, t.lengths, nlen);
                if ((err < 0) || ((err > 0) && (nlen - lencode.count[0] != 1))) { DAMAGED (); }
                err = HuffConstruct (distcode, t.lengths + nlen, ndist);
                if ((err < 0) || ((err > 0) && (ndist - distcode.count[0] != 1))) { DAMAGED (); }
                InflateCodes (s, out, lencode, distcode);
            }
            else
            {
                DAMAGED ();
            }
        } while (!last);
        if (s.end - s.pos < 4) { DAMAGED (); }
        uint32_t want = (uint32_t (At (in, s.pos)) << 24) | (uint32_t (At (in, s.pos + 1)) << 16) | (uint32_t (At (in, s.pos + 2)) << 8) | At (in, s.pos + 3);
        out.adlerOn   = false;
        if (want != (((out.adlerB % 65521u) << 16) | (out.adlerA % 65521u))) { DAMAGED (); }
        pos = s.pos + 4;
    }
} // InflateZlibRegion

//-----------------------------------------------------------------------------
// zstd
//-----------------------------------------------------------------------------
// bit stream consumed from its last byte toward its first (FSE and Huffman streams)
struct BackBits_t
{
    Reader_t * r;
    uint32_t   start;
    int32_t    bitPos; // bits not yet consumed
};

//-----------------------------------------------------------------------------
void BackInit (BackBits_t & b, Reader_t * rd, uint32_t s, uint32_t size)
{
    if (size == 0) { DAMAGED (); }
    b.r             = rd;
    b.start         = s;
    rd->floorSector = s >> 9; // nothing before the stream is wanted from a load
    uint8_t last    = At (*rd, s + size - 1);
    if (last == 0) { DAMAGED (); }
    b.bitPos = int32_t ((size - 1) * 8) + HighBit (last);
} // BackInit

//-----------------------------------------------------------------------------
// the n (0..24) bits above the current position, most significant first; bits before the stream start read as zero
inline uint32_t Peek (const BackBits_t & b, int n)
{
    uint32_t Response = 0;
    if (n)
    {
        int32_t lo = b.bitPos - n;
        if (lo >= 0)
        {
            int      shift  = lo & 7;
            int      nbytes = (shift + n + 7) >> 3;
            uint32_t base   = b.start + uint32_t (lo >> 3);
            for (int i = nbytes - 1; i >= 0; i--) { Response = (Response << 8) | At (*b.r, base + uint32_t (i)); }
            Response = (Response >> shift) & ((1u << n) - 1);
        }
        else
        {
            for (int i = 0; i < n; i++)
            {
                int32_t p = b.bitPos - 1 - i;
                Response <<= 1;
                if (p >= 0) { Response |= uint32_t ((At (*b.r, b.start + uint32_t (p >> 3)) >> (p & 7)) & 1); }
            }
        }
    }
    return Response;
} // Peek

//-----------------------------------------------------------------------------
uint32_t Get (BackBits_t & b, int n)
{
    uint32_t Response;
    if (n > 24)
    {
        Response = Get (b, n - 16) << 16;
        Response |= Get (b, 16);
    }
    else
    {
        Response = Peek (b, n);
        b.bitPos -= n;
    }
    return Response;
} // Get

// forward, least significant bit first (FSE table descriptions)
struct TableBits_t
{
    Reader_t * r;
    uint32_t   start;
    uint32_t   limit; // bytes available
    uint32_t   bit;
};

//-----------------------------------------------------------------------------
uint32_t TableGet (TableBits_t & b, int n)
{
    uint32_t v = 0;
    for (int i = 0; i < n; i++)
    {
        uint32_t p = b.bit + uint32_t (i);
        if ((p >> 3) >= b.limit) { DAMAGED (); }
        v |= uint32_t ((At (*b.r, b.start + (p >> 3)) >> (p & 7)) & 1) << i;
    }
    b.bit += uint32_t (n);
    return v;
} // TableGet

struct FseEntry_t
{
    uint16_t base;
    uint8_t  sym;
    uint8_t  nb;
};

struct FseTable_t
{
    FseEntry_t * e;
    int8_t       capLog;
    int8_t       al; // -1: not valid
};

//-----------------------------------------------------------------------------
void FseBuild (FseTable_t & t, const int16_t * freq, int nsym, int al)
{
    if (al > t.capLog) { DAMAGED (); }
    const int size = 1 << al;
    uint16_t  stateDesc[64];
    int       high = size;
    for (int s = 0; s < nsym; s++)
    {
        if (freq[s] == -1)
        {
            t.e[--high].sym = uint8_t (s);
            stateDesc[s]    = 1;
        }
    }
    const int step = (size >> 1) + (size >> 3) + 3;
    const int mask = size - 1;
    int       pos  = 0;
    for (int s = 0; s < nsym; s++)
    {
        if (freq[s] > 0)
        {
            stateDesc[s] = uint16_t (freq[s]);
            for (int i = 0; i < freq[s]; i++)
            {
                t.e[pos].sym = uint8_t (s);
                do { pos = (pos + step) & mask; } while (pos >= high);
            }
        }
    }
    if (pos != 0) { DAMAGED (); }
    for (int i = 0; i < size; i++)
    {
        uint16_t next = stateDesc[t.e[i].sym]++;
        t.e[i].nb     = uint8_t (al - HighBit (next));
        t.e[i].base   = uint16_t ((uint32_t (next) << t.e[i].nb) - uint32_t (size));
    }
    t.al = int8_t (al);
} // FseBuild

//-----------------------------------------------------------------------------
// reads an FSE table description at pos (at most avail bytes), builds t, returns the bytes used
uint32_t FseRead (Reader_t & in, uint32_t pos, uint32_t avail, FseTable_t & t, int maxSym, int maxLog)
{
    TableBits_t b{&in, pos, avail, 0};
    int         al = 5 + int (TableGet (b, 4));
    if (al > maxLog) { DAMAGED (); }
    int32_t remaining = 1 << al;
    int16_t freq[64];
    int     symb = 0;
    while ((remaining > 0) && (symb <= maxSym))
    {
        int      bits  = HighBit (uint32_t (remaining + 1)) + 1;
        uint32_t val   = TableGet (b, bits);
        uint32_t lower = (1u << (bits - 1)) - 1;
        uint32_t thr   = (1u << bits) - 1 - uint32_t (remaining + 1);
        if ((val & lower) < thr)
        {
            b.bit--;
            val &= lower;
        }
        else if (val > lower)
        {
            val -= thr;
        }
        int16_t proba = int16_t (int32_t (val) - 1);
        remaining -= (proba < 0) ? -proba : proba;
        freq[symb++] = proba;
        if (proba == 0)
        {
            uint32_t repeat = TableGet (b, 2);
            bool     More   = true;
            while (More)
            {
                for (uint32_t i = 0; (i < repeat) && (symb <= maxSym); i++) { freq[symb++] = 0; }
                if (repeat == 3) { repeat = TableGet (b, 2); }
                else { More = false; }
            }
        }
    }
    if ((remaining != 0) || (symb > maxSym + 1)) { DAMAGED (); }
    FseBuild (t, freq, symb, al);
    return (b.bit + 7) >> 3;
} // FseRead

const int16_t LLDefault[36] FSQ_ROM = {4, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 2, 1, 1, 1, 1, 1, -1, -1, -1, -1};
const int16_t MLDefault[53] FSQ_ROM = {1, 4, 3, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                                       1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, -1, -1};
const int16_t OFDefault[29] FSQ_ROM = {1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1};

const uint32_t LLBase[36] FSQ_ROM = {0,  1,  2,  3,  4,  5,  6,  7,  8,  9,   10,  11,  12,   13,   14,   15,   16,    18,
                                     20, 22, 24, 28, 32, 40, 48, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536};
const uint8_t  LLBits[36] FSQ_ROM = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
const uint32_t MLBase[53] FSQ_ROM = {3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18,  19,  20,  21,   22,   23,   24,   25,    26,    27,   28, 29,
                                     30, 31, 32, 33, 34, 35, 37, 39, 41, 43, 47, 51, 59, 67, 83, 99, 131, 259, 515, 1027, 2051, 4099, 8195, 16387, 32771, 65539};
const uint8_t  MLBits[53] FSQ_ROM = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                     0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 3, 4, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

struct Zstd_t
{
    State_t * S;
    // tables that live for a frame
    uint8_t    hufSym[2048];
    uint8_t    hufNb[2048];
    FseEntry_t llE[512], ofE[256], mlE[512];
    FseTable_t ll, of, ml;
    int        hufBits; // 0: no table yet
    uint32_t   rep[3];
    // literal source of the current block
    int        litMode; // 0 raw, 1 rle, 2 huffman
    uint32_t   litLeft;
    uint32_t   litRawPos;
    int        nStreams, curStream;
    uint32_t   sStart[4];
    uint32_t   sSize[4], sRegen[4];
    uint32_t   curLeft;
    BackBits_t litBits;
    uint8_t    litRle;
};

//-----------------------------------------------------------------------------
void StartStream (Zstd_t & z, int k)
{
    z.curStream = k;
    BackInit (z.litBits, &z.S->lit, z.sStart[k], z.sSize[k]);
    z.curLeft = z.sRegen[k];
} // StartStream

//-----------------------------------------------------------------------------
inline uint8_t NextLiteral (Zstd_t & z)
{
    uint8_t Response;
    if (z.litLeft == 0) { DAMAGED (); }
    z.litLeft--;
    if (z.litMode == 0)
    {
        Response = At (z.S->hdr, z.litRawPos++);
    }
    else if (z.litMode == 1)
    {
        Response = z.litRle;
    }
    else
    {
        while (z.curLeft == 0)
        {
            if (z.litBits.bitPos != 0) { DAMAGED (); }
            if (z.curStream + 1 >= z.nStreams) { DAMAGED (); }
            StartStream (z, z.curStream + 1);
        }
        uint32_t idx = Peek (z.litBits, z.hufBits);
        z.litBits.bitPos -= z.hufNb[idx];
        z.curLeft--;
        Response = z.hufSym[idx];
    }
    return Response;
} // NextLiteral

//-----------------------------------------------------------------------------
// Huffman tree description at pos; returns its size in bytes. The weights sit in the top of hufNb while the table is built.
uint32_t ReadHufTree (Zstd_t & z, uint32_t pos, uint32_t avail)
{
    Reader_t & hdr = z.S->hdr;
    if (avail < 1) { DAMAGED (); }
    uint8_t * weights = z.hufNb + 1792; // scratch: the top 256 entries, which are filled last
    int       n       = 0;
    uint8_t   hb      = At (hdr, pos);
    uint32_t  used;
    if (hb >= 128)
    {
        // four bits per weight
        n               = hb - 127;
        uint32_t nbytes = uint32_t (n + 1) / 2;
        if (avail < 1 + nbytes) { DAMAGED (); }
        for (int i = 0; i < n; i++)
        {
            uint8_t b  = At (hdr, pos + 1 + uint32_t (i / 2));
            weights[i] = (i & 1) ? (b & 0x0F) : (b >> 4);
        }
        used = 1 + nbytes;
    }
    else
    {
        // FSE compressed weights, two interleaved states
        uint32_t csize = hb;
        if ((csize == 0) || (avail < 1 + csize)) { DAMAGED (); }
        FseEntry_t wE[64];
        FseTable_t wt{wE, 6, -1};
        uint32_t   tsize = FseRead (hdr, pos + 1, csize, wt, 12, 6);
        if (tsize >= csize) { DAMAGED (); }
        BackBits_t b;
        BackInit (b, &hdr, pos + 1 + tsize, csize - tsize);
        uint32_t s1   = Get (b, wt.al), s2 = Get (b, wt.al);
        bool     More = true;
        while (More)
        {
            if (n >= 254) { DAMAGED (); }
            weights[n++] = wt.e[s1].sym;
            s1           = wt.e[s1].base + Get (b, wt.e[s1].nb);
            if (b.bitPos < 0)
            {
                weights[n++] = wt.e[s2].sym;
                More         = false;
            }
            else
            {
                if (n >= 254) { DAMAGED (); }
                weights[n++] = wt.e[s2].sym;
                s2           = wt.e[s2].base + Get (b, wt.e[s2].nb);
                if (b.bitPos < 0)
                {
                    weights[n++] = wt.e[s1].sym;
                    More         = false;
                }
            }
        }
        used = 1 + csize;
    }
    // the last weight is implied: the weights sum to a power of two
    uint32_t sum = 0;
    for (int i = 0; i < n; i++)
    {
        if (weights[i] > 11) { DAMAGED (); }
        if (weights[i]) { sum += 1u << (weights[i] - 1); }
    }
    if (sum == 0) { DAMAGED (); }
    int      maxBits = HighBit (sum) + 1;
    uint32_t left    = (1u << maxBits) - sum;
    if ((maxBits > 11) || ((left & (left - 1)) != 0)) { DAMAGED (); }
    weights[n++] = uint8_t (HighBit (left) + 1);
    // codes of length maxBits get the lowest indexes
    uint16_t rankCount[13], rankIdx[13];
    for (int i = 0; i < 13; i++)
    {
        rankCount[i] = 0;
        rankIdx[i]   = 0;
    }
    for (int i = 0; i < n; i++)
    {
        if (weights[i]) { rankCount[maxBits + 1 - weights[i]]++; }
    }
    rankIdx[maxBits] = 0;
    for (int i = maxBits; i >= 1; i--) { rankIdx[i - 1] = uint16_t (rankIdx[i] + rankCount[i] * (1u << (maxBits - i))); }
    if (rankIdx[0] != (1u << maxBits)) { DAMAGED (); }
    // pass 1: the symbols (hufSym does not overlap the scratch)
    for (int i = 0; i < n; i++)
    {
        if (weights[i])
        {
            int      bits = maxBits + 1 - weights[i];
            uint32_t len  = 1u << (maxBits - bits);
            uint32_t code = rankIdx[bits];
            for (uint32_t k = 0; k < len; k++) { z.hufSym[code + k] = uint8_t (i); }
            rankIdx[bits] = uint16_t (rankIdx[bits] + len);
        }
    }
    // pass 2: the bit counts, from the layout itself: the codes of each length form one run, longest first
    uint32_t idx = 0;
    for (int bits = maxBits; bits >= 1; bits--)
    {
        uint32_t run = uint32_t (rankCount[bits]) << (maxBits - bits);
        for (uint32_t k = 0; k < run; k++) { z.hufNb[idx++] = uint8_t (bits); }
    }
    z.hufBits = maxBits;
    if (uint8_t (maxBits) > z.S->out.st->maxHufBits) { z.S->out.st->maxHufBits = uint8_t (maxBits); }
    return used;
} // ReadHufTree

//-----------------------------------------------------------------------------
// returns the position right after the literals section
uint32_t SetupLiterals (Zstd_t & z, uint32_t pos, uint32_t end)
{
    uint32_t   Response;
    Reader_t & hdr = z.S->hdr;
    if (pos >= end) { DAMAGED (); }
    uint8_t b0   = At (hdr, pos);
    int     type = b0 & 3;
    int     sf   = (b0 >> 2) & 3;
    z.S->out.st->litModes[type]++;
    if (type < 2)
    {
        // raw or one repeated byte
        uint32_t regen;
        uint32_t hsize;
        if ((sf & 1) == 0)
        {
            regen = b0 >> 3;
            hsize = 1;
        }
        else if (sf == 1)
        {
            regen = (b0 >> 4) | (uint32_t (At (hdr, pos + 1)) << 4);
            hsize = 2;
        }
        else
        {
            regen = (b0 >> 4) | (uint32_t (At (hdr, pos + 1)) << 4) | (uint32_t (At (hdr, pos + 2)) << 12);
            hsize = 3;
        }
        z.litLeft = regen;
        if (type == 0)
        {
            z.litMode   = 0;
            z.litRawPos = pos + hsize;
            if (z.litRawPos + regen > end) { DAMAGED (); }
            Response = z.litRawPos + regen;
        }
        else
        {
            z.litMode = 1;
            if (pos + hsize >= end) { DAMAGED (); }
            z.litRle = At (hdr, pos + hsize);
            Response = pos + hsize + 1;
        }
    }
    else
    {
        // Huffman coded, with a new tree or the previous one
        uint32_t regen, comp, hsize;
        uint32_t lo = uint32_t (b0) | (uint32_t (At (hdr, pos + 1)) << 8) | (uint32_t (At (hdr, pos + 2)) << 16) | (uint32_t (At (hdr, pos + 3)) << 24);
        uint32_t hi = At (hdr, pos + 4);
        if ((sf == 0) || (sf == 1))
        {
            regen = (lo >> 4) & 0x3FF;
            comp  = (lo >> 14) & 0x3FF;
            hsize = 3;
        }
        else if (sf == 2)
        {
            regen = (lo >> 4) & 0x3FFF;
            comp  = (lo >> 18) & 0x3FFF;
            hsize = 4;
        }
        else
        {
            regen = (lo >> 4) & 0x3FFFF;
            comp  = ((lo >> 22) | (hi << 10)) & 0x3FFFF;
            hsize = 5;
        }
        z.nStreams    = (sf == 0) ? 1 : 4;
        uint32_t p    = pos + hsize;
        uint32_t pend = p + comp;
        if (pend > end) { DAMAGED (); }
        if (type == 2) { p += ReadHufTree (z, p, pend - p); }
        else if (z.hufBits == 0) { DAMAGED (); }
        z.litMode = 2;
        z.litLeft = regen;
        if (z.nStreams == 1)
        {
            z.sStart[0] = p;
            z.sSize[0]  = pend - p;
            z.sRegen[0] = regen;
        }
        else
        {
            if (pend - p < 6) { DAMAGED (); }
            uint32_t s1 = At (hdr, p) | (uint32_t (At (hdr, p + 1)) << 8);
            uint32_t s2 = At (hdr, p + 2) | (uint32_t (At (hdr, p + 3)) << 8);
            uint32_t s3 = At (hdr, p + 4) | (uint32_t (At (hdr, p + 5)) << 8);
            p += 6;
            if (s1 + s2 + s3 > pend - p) { DAMAGED (); }
            uint32_t q  = (regen + 3) / 4;
            z.sStart[0] = p;
            z.sSize[0]  = s1;
            z.sRegen[0] = q;
            z.sStart[1] = p + s1;
            z.sSize[1]  = s2;
            z.sRegen[1] = q;
            z.sStart[2] = p + s1 + s2;
            z.sSize[2]  = s3;
            z.sRegen[2] = q;
            z.sStart[3] = p + s1 + s2 + s3;
            z.sSize[3]  = pend - z.sStart[3];
            if (regen < 3 * q) { DAMAGED (); }
            z.sRegen[3] = regen - 3 * q;
        }
        if (regen > 0)
        {
            StartStream (z, 0);
        }
        else
        {
            z.curLeft        = 0;
            z.curStream      = z.nStreams - 1;
            z.litBits.bitPos = 0;
        }
        Response = pend;
    }
    return Response;
} // SetupLiterals

//-----------------------------------------------------------------------------
// returns the bytes the table description used
uint32_t SetupTable (Zstd_t & z, FseTable_t & t, int mode, uint32_t pos, uint32_t end, const int16_t * def, int defCount, int defLog, int maxSym, int maxLog, int which)
{
    Reader_t & hdr  = z.S->hdr;
    uint32_t   used = 0;
    if (mode == 0)
    {
        // predefined distribution
        int16_t freq[53];
        for (int i = 0; i < defCount; i++) { freq[i] = int16_t (FSQ_ROM16 (def, i)); }
        FseBuild (t, freq, defCount, defLog);
    }
    else if (mode == 1)
    {
        // one symbol
        if (pos >= end) { DAMAGED (); }
        uint8_t s = At (hdr, pos);
        if (s > maxSym) { DAMAGED (); }
        t.e[0].sym  = s;
        t.e[0].nb   = 0;
        t.e[0].base = 0;
        t.al        = 0;
        used        = 1;
    }
    else if (mode == 2)
    {
        used = FseRead (hdr, pos, end - pos, t, maxSym, maxLog);
    }
    else if (t.al < 0)
    {
        // repeat, with nothing to repeat
        DAMAGED ();
    }
    FseqDecoderStats_t * st = z.S->out.st;
    if ((t.al > 0) && (uint8_t (t.al) > st->maxSeqLog[which])) { st->maxSeqLog[which] = uint8_t (t.al); }
    return used;
} // SetupTable

//-----------------------------------------------------------------------------
void CompressedBlock (Zstd_t & z, uint32_t pos, uint32_t size)
{
    Reader_t & hdr = z.S->hdr;
    Sink_t &   out = z.S->out;
    uint32_t   end = pos + size;
    uint32_t   p   = SetupLiterals (z, pos, end);
    if (p >= end) { DAMAGED (); }
    uint32_t nbSeq;
    uint8_t  b0 = At (hdr, p);
    if (b0 == 0)
    {
        nbSeq = 0;
        p += 1;
    }
    else if (b0 < 128)
    {
        nbSeq = b0;
        p += 1;
    }
    else if (b0 < 255)
    {
        nbSeq = (uint32_t (b0 - 128) << 8) + At (hdr, p + 1);
        p += 2;
    }
    else
    {
        nbSeq = At (hdr, p + 1) + (uint32_t (At (hdr, p + 2)) << 8) + 0x7F00;
        p += 3;
    }
    if (nbSeq > 0)
    {
        if (p >= end) { DAMAGED (); }
        uint8_t modes = At (hdr, p++);
        if (modes & 3) { DAMAGED (); }
        p += SetupTable (z, z.ll, (modes >> 6) & 3, p, end, LLDefault, 36, 6, 35, 9, 0);
        p += SetupTable (z, z.of, (modes >> 4) & 3, p, end, OFDefault, 29, 5, 31, 8, 1);
        p += SetupTable (z, z.ml, (modes >> 2) & 3, p, end, MLDefault, 53, 6, 52, 9, 2);
        if (p >= end) { DAMAGED (); }
        BackBits_t b;
        BackInit (b, &z.S->seq, p, end - p);
        uint32_t sLL = Get (b, z.ll.al), sOF = Get (b, z.of.al), sML = Get (b, z.ml.al);
        for (uint32_t i = 0; i < nbSeq; i++)
        {
            uint8_t ofc = z.of.e[sOF].sym, llc = z.ll.e[sLL].sym, mlc = z.ml.e[sML].sym;
            if ((ofc > 31) || (llc > 35) || (mlc > 52)) { DAMAGED (); }
            uint32_t offv = (1u << ofc) + Get (b, ofc);
            uint32_t mlen = FSQ_ROM32 (MLBase, mlc) + Get (b, FSQ_ROM8 (MLBits, mlc));
            uint32_t llen = FSQ_ROM32 (LLBase, llc) + Get (b, FSQ_ROM8 (LLBits, llc));
            if (i + 1 < nbSeq)
            {
                sLL = z.ll.e[sLL].base + Get (b, z.ll.e[sLL].nb);
                sML = z.ml.e[sML].base + Get (b, z.ml.e[sML].nb);
                sOF = z.of.e[sOF].base + Get (b, z.of.e[sOF].nb);
            }
            if (b.bitPos < 0) { DAMAGED (); }
            uint32_t offset;
            if (offv > 3)
            {
                offset   = offv - 3;
                z.rep[2] = z.rep[1];
                z.rep[1] = z.rep[0];
                z.rep[0] = offset;
            }
            else
            {
                // one of the three most recent offsets
                uint32_t idx = offv - 1;
                if (llen == 0) { idx++; }
                if (idx == 0)
                {
                    offset = z.rep[0];
                }
                else
                {
                    offset = (idx < 3) ? z.rep[idx] : z.rep[0] - 1;
                    if (offset == 0) { DAMAGED (); }
                    if (idx > 1) { z.rep[2] = z.rep[1]; }
                    z.rep[1] = z.rep[0];
                    z.rep[0] = offset;
                }
            }
            for (uint32_t k = 0; k < llen; k++) { Literal (out, NextLiteral (z)); }
            Match (out, offset, mlen);
        }
        if (b.bitPos != 0) { DAMAGED (); }
    }
    else if (p != end)
    {
        DAMAGED ();
    }
    while (z.litLeft) { Literal (out, NextLiteral (z)); }
    if ((z.litMode == 2) && (z.litBits.bitPos != 0)) { DAMAGED (); }
} // CompressedBlock

//-----------------------------------------------------------------------------
// one frame at pos; returns the position after it
uint32_t ZstdFrame (Zstd_t & z, uint32_t pos, uint32_t end)
{
    uint32_t             Response;
    Reader_t &           hdr = z.S->hdr;
    Sink_t &             out = z.S->out;
    FseqDecoderStats_t * st  = out.st;
    NEED (pos, end, 4);
    uint32_t magic = At (hdr, pos) | (uint32_t (At (hdr, pos + 1)) << 8) | (uint32_t (At (hdr, pos + 2)) << 16) | (uint32_t (At (hdr, pos + 3)) << 24);
    if ((magic & 0xFFFFFFF0u) == 0x184D2A50u)
    {
        // skippable frame
        NEED (pos, end, 8);
        uint32_t n = At (hdr, pos + 4) | (uint32_t (At (hdr, pos + 5)) << 8) | (uint32_t (At (hdr, pos + 6)) << 16) | (uint32_t (At (hdr, pos + 7)) << 24);
        NEED (pos + 8, end, n);
        Response = pos + 8 + n;
    }
    else
    {
        if (magic != 0xFD2FB528u) { DAMAGED (); }
        uint32_t p        = pos + 4;
        NEED (p, end, 1);
        uint8_t  fhd      = At (hdr, p++);
        int      fcsFlag  = fhd >> 6;
        bool     single   = (fhd >> 5) & 1;
        bool     checksum = (fhd >> 2) & 1;
        if (fhd & 0x08) { DAMAGED (); }
        if (!single)
        {
            NEED (p, end, 1);
            uint8_t wd  = At (hdr, p++);
            int     exp = 10 + (wd >> 3);
            if (exp <= 30)
            {
                uint32_t base = 1u << exp;
                uint32_t win  = base + (base >> 3) * (wd & 7);
                if (win > st->maxWindow) { st->maxWindow = win; }
            }
        }
        if (fhd & 3) { DAMAGED (); } // a dictionary
        uint32_t fcsBytes = (fcsFlag == 0) ? (single ? 1u : 0u) : (1u << fcsFlag);
        NEED (p, end, fcsBytes);
        p += fcsBytes;
        st->frames++;
        out.frameBase = out.total;
        z.hufBits     = 0;
        z.ll.al       = -1;
        z.of.al       = -1;
        z.ml.al       = -1;
        z.rep[0]      = 1;
        z.rep[1]      = 4;
        z.rep[2]      = 8;
        bool last     = false;
        while (!last)
        {
            NEED (p, end, 3);
            uint32_t bh = At (hdr, p) | (uint32_t (At (hdr, p + 1)) << 8) | (uint32_t (At (hdr, p + 2)) << 16);
            p += 3;
            last           = bh & 1;
            int      type  = (bh >> 1) & 3;
            uint32_t bsize = bh >> 3;
            if (type == 0)
            {
                NEED (p, end, bsize);
                for (uint32_t i = 0; i < bsize; i++) { Literal (out, At (hdr, p + i)); }
                p += bsize;
            }
            else if (type == 1)
            {
                NEED (p, end, 1);
                uint8_t c = At (hdr, p++);
                for (uint32_t i = 0; i < bsize; i++) { Literal (out, c); }
            }
            else if (type == 2)
            {
                NEED (p, end, bsize);
                CompressedBlock (z, p, bsize);
                p += bsize;
            }
            else
            {
                DAMAGED ();
            }
            st->zstdBlocks[type]++;
        }
        if (checksum)
        {
            NEED (p, end, 4);
            p += 4;
        }
        Response = p;
    }
    return Response;
} // ZstdFrame

//-----------------------------------------------------------------------------
void Convert (State_t & S, c_FseqDecoderIo & io)
{
    Reader_t &           hdr = S.hdr;
    Sink_t &             out = S.out;
    FseqDecoderStats_t * st  = out.st;
    uint8_t              h[32];
    if (hdr.size < 32) { Fail (FSEQ_DECODER_NOT_FSEQ); }
    for (int i = 0; i < 32; i++) { h[i] = At (hdr, uint32_t (i)); }
    if ((memcmp (h, "PSEQ", 4) != 0) || (h[7] != 2)) { Fail (FSEQ_DECODER_NOT_FSEQ); }
    uint32_t dataOff  = h[4] | (uint32_t (h[5]) << 8);
    uint32_t varOff   = h[8] | (uint32_t (h[9]) << 8);
    uint32_t channels = h[10] | (uint32_t (h[11]) << 8) | (uint32_t (h[12]) << 16) | (uint32_t (h[13]) << 24);
    uint32_t frames   = h[14] | (uint32_t (h[15]) << 8) | (uint32_t (h[16]) << 16) | (uint32_t (h[17]) << 24);
    uint8_t  ctype    = h[20] & 0x0F;
    uint32_t nblocks  = (uint32_t (h[20] & 0xF0) << 4) | h[21];
    st->compressionType = ctype;
    st->channels        = channels;
    st->fseqFrames      = frames;
    st->blocks          = nblocks;
    if ((ctype != 1) && (ctype != 2)) { Fail (FSEQ_DECODER_NOT_FSEQ); }
    uint32_t indexBytes = 8 * nblocks;
    if ((32 + indexBytes > dataOff) || (dataOff > hdr.size)) { DAMAGED (); }
    uint32_t newData = dataOff - indexBytes;
    uint64_t raw     = uint64_t (channels) * frames;
    if (raw + newData > 0xFFFFFFFFull) { Fail (FSEQ_DECODER_TOO_LARGE); }
    // the tables first: too little memory is then found before the output file is set up
    size_t TableBytes = (ctype == 1) ? sizeof (Zstd_t) : sizeof (InflateTables_t);
    S.tables          = io.Alloc (TableBytes);
    if (!S.tables) { Fail (FSEQ_DECODER_NO_MEMORY); }
    st->allocBytes += uint32_t (TableBytes);
    if (!io.BeginOutput (newData + uint32_t (raw))) { Fail (FSEQ_DECODER_NO_ROOM); }
    out.limit = newData + uint32_t (raw);
    // the header without the block index: compression fields cleared, offsets moved up
    uint32_t newVar = (varOff >= 32 + indexBytes) ? varOff - indexBytes : varOff;
    h[4]            = uint8_t (newData);
    h[5]            = uint8_t (newData >> 8);
    h[8]            = uint8_t (newVar);
    h[9]            = uint8_t (newVar >> 8);
    h[20]           = 0;
    h[21]           = 0;
    for (int i = 0; i < 32; i++) { Put (out, h[i]); }
    for (uint32_t p = 32 + indexBytes; p < dataOff; p++) { Put (out, At (hdr, p)); }
    uint32_t off = dataOff;
    Zstd_t * z   = nullptr;
    if (ctype == 1)
    {
        z            = static_cast<Zstd_t *> (S.tables);
        z->S         = &S;
        z->ll.e      = z->llE;
        z->ll.capLog = 9;
        z->ll.al     = -1;
        z->of.e      = z->ofE;
        z->of.capLog = 8;
        z->of.al     = -1;
        z->ml.e      = z->mlE;
        z->ml.capLog = 9;
        z->ml.al     = -1;
        z->hufBits   = 0;
    }
    for (uint32_t i = 0; i < nblocks; i++)
    {
        uint8_t e[8];
        for (int k = 0; k < 8; k++) { e[k] = At (hdr, 32 + 8 * i + uint32_t (k)); }
        uint32_t firstFrame = e[0] | (uint32_t (e[1]) << 8) | (uint32_t (e[2]) << 16) | (uint32_t (e[3]) << 24);
        uint32_t len        = e[4] | (uint32_t (e[5]) << 8) | (uint32_t (e[6]) << 16) | (uint32_t (e[7]) << 24);
        if (len)
        {
            if (len > hdr.size - off) { DAMAGED (); }
            if (uint64_t (out.total - newData) != uint64_t (firstFrame) * channels) { DAMAGED (); }
            if (ctype == 1)
            {
                uint32_t pos = off, end = off + len;
                while (pos < end) { pos = ZstdFrame (*z, pos, end); }
            }
            else
            {
                InflateZlibRegion (S, *static_cast<InflateTables_t *> (S.tables), off, len);
            }
            off += len;
        }
    }
    if (uint64_t (out.total - newData) != raw) { DAMAGED (); }
    SinkFlush (out);
} // Convert
} // namespace

//-----------------------------------------------------------------------------
int FseqDecoderRun (c_FseqDecoderIo & Io, const FseqDecoderConfig_t & Config, FseqDecoderStats_t & Stats)
{
    int       Response = FSEQ_DECODER_BAD_CONFIG;
    State_t * S        = nullptr;
    uint8_t * caches   = nullptr;
    uint8_t * segs[4]  = {nullptr, nullptr, nullptr, nullptr};

    memset (&Stats, 0, sizeof (Stats));
    do // once
    {
        uint32_t ringBytes = Config.ringBytes;
        uint32_t nseg      = Config.ringSegments ? Config.ringSegments : 1;
        uint32_t inSec     = Config.inSectors ? Config.inSectors : 1;
        uint32_t hSlots    = Config.histSlots ? Config.histSlots : 1;
        uint32_t hSec      = Config.histSectors ? Config.histSectors : 1;
        if ((ringBytes < 512) || ((ringBytes & (ringBytes - 1)) != 0) || (hSlots > 4) || (inSec > 64) || (hSec > 64))
        {
            break;
        }
        if (((nseg != 1) && (nseg != 2) && (nseg != 4)) || (ringBytes / nseg < 512))
        {
            break;
        }

        Response           = FSEQ_DECODER_NO_MEMORY;
        uint32_t segBytes  = ringBytes / nseg;
        uint32_t inBytes   = (1 + 2 * inSec) * 512;
        uint32_t hBytes    = hSlots * hSec * 512;
        bool     haveRing  = true;
        S                  = static_cast<State_t *> (Io.Alloc (sizeof (State_t)));
        if (S) { memset (S, 0, sizeof (State_t)); } // before anything can fail: the cleanup below reads S->tables
        for (uint32_t i = 0; i < nseg; i++)
        {
            segs[i] = static_cast<uint8_t *> (Io.Alloc (segBytes));
            if (!segs[i]) { haveRing = false; }
        }
        caches = static_cast<uint8_t *> (Io.Alloc (inBytes + hBytes));
        if (!S || !haveRing || !caches)
        {
            break;
        }

        Response = FSEQ_DECODER_NOT_FSEQ;
        if (0 == Io.InputSize ())
        {
            break;
        }

        Stats.allocBytes       = uint32_t (sizeof (State_t)) + ringBytes + inBytes + hBytes;
        Reader_t * readers[3]  = {&S->hdr, &S->lit, &S->seq};
        for (int i = 0; i < 3; i++)
        {
            Reader_t * r = readers[i];
            r->io        = &Io;
            r->st        = &Stats;
            r->size      = Io.InputSize ();
            r->buf       = caches + (i == 0 ? 0 : (512 + uint32_t (i - 1) * inSec * 512));
            r->nsec      = uint8_t (i == 0 ? 1 : inSec);
            r->backward  = (i != 0); // the literal and sequence streams are read from their end
        }
        S->out.io      = &Io;
        S->out.st      = &Stats;
        S->out.rsize   = ringBytes;
        S->out.mask    = ringBytes - 1;
        S->out.segMask = segBytes - 1;
        S->out.limit   = 0xFFFFFFFFu;
        S->out.hbuf    = caches + inBytes;
        S->out.nslots  = uint8_t (hSlots);
        S->out.hsec    = uint8_t (hSec);
        for (uint32_t i = 0; i < 4; i++) { S->out.seg[i] = segs[i]; }
        uint8_t shift = 0;
        while ((1u << shift) < segBytes) { shift++; }
        S->out.segShift = shift;

        pState = S;
        if (0 == setjmp (S->env))
        {
            Convert (*S, Io);
            Response = FSEQ_DECODER_OK;
        }
        else
        {
            // an error left Convert through Fail
            Response = S->failCode;
        }
        Stats.outBytes = S->out.total;
        pState         = nullptr;
    } while (false);

    if (S && S->tables) { Io.Release (S->tables); }
    if (caches) { Io.Release (caches); }
    for (uint32_t i = 0; i < 4; i++)
    {
        if (segs[i]) { Io.Release (segs[i]); }
    }
    if (S) { Io.Release (S); }

    return Response;
} // FseqDecoderRun
