#pragma once
/*
* FseqDecoder.hpp - Low RAM decoder for FSEQ V2 compressed files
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
*   Converts an FSEQ V2 file whose frame data is compressed (zstd or zlib blocks)
*   into the uncompressed FSEQ V2 file the player reads. Written for a few KB of
*   RAM: a compressed block is never loaded, and the match history is the output
*   file itself (a RAM ring for near matches, a read back from the card for far
*   ones). No dependency on the rest of the firmware, so the same file builds
*   on a PC for testing.
*/

#include <stddef.h>
#include <stdint.h>

struct FseqDecoderStats_t
{
    uint32_t outBytes;
    uint32_t literalBytes;
    uint32_t matchBytes;
    uint32_t matches;
    uint32_t matchesFar;      ///< distance beyond the RAM ring
    uint32_t histReads;       ///< read-backs from the output file (card commands)
    uint32_t histSectors;     ///< sectors those carried
    uint32_t inReads;         ///< reads of the compressed file (card commands)
    uint32_t inSectors;       ///< sectors those carried
    uint32_t chunkWrites;     ///< writes to the output file (one ring segment each)
    uint32_t frames;          ///< compressed streams decoded
    uint32_t zstdBlocks[3];   ///< raw, rle, compressed
    uint32_t litModes[4];     ///< raw, rle, huffman, treeless
    uint32_t maxWindow;
    uint32_t allocBytes;      ///< total taken through the Io alloc
    uint32_t compressionType; ///< 1 zstd, 2 zlib
    uint32_t channels;
    uint32_t fseqFrames;
    uint32_t blocks;
    uint8_t  maxHufBits;
    uint8_t  maxSeqLog[3];    ///< ll, of, ml
};

/// What the decoder needs from its host: the two files and memory.
class c_FseqDecoderIo
{
public:
    virtual ~c_FseqDecoderIo () {}
    virtual uint32_t InputSize () = 0;
    virtual bool     ReadInput (uint32_t Sector, uint32_t Count, uint8_t * Buffer) = 0;       ///< compressed file, Count sectors of 512 bytes
    virtual bool     BeginOutput (uint32_t TotalBytes) = 0;                                   ///< create the output, false when it does not fit
    virtual bool     WriteOutput (uint32_t Position, const uint8_t * Data, uint32_t Size) = 0; ///< strictly sequential
    virtual bool     ReadOutput (uint32_t Sector, uint32_t Count, uint8_t * Buffer) = 0;      ///< read back what was written
    virtual void *   Alloc (size_t Size) = 0;
    virtual void     Release (void * Memory) = 0;
};

struct FseqDecoderConfig_t
{
    uint32_t ringBytes;    ///< RAM history: a power of two, 512 or more
    uint8_t  ringSegments; ///< 1, 2 or 4: the ring is allocated in that many equal pieces, each written to the card when full
    uint8_t  histSlots;    ///< read-back cache: 1 to 4 slots ...
    uint8_t  histSectors;  ///< ... of this many sectors each
    uint8_t  inSectors;    ///< sectors per load of the two bit stream readers, which load backward and stop at the stream start
};

#define FSEQ_DECODER_OK          0
#define FSEQ_DECODER_NO_MEMORY  -1 ///< an allocation failed
#define FSEQ_DECODER_BAD_CONFIG -2
#define FSEQ_DECODER_NO_ROOM    -3 ///< BeginOutput refused the size
#define FSEQ_DECODER_IO_ERROR   -4 ///< a card read or write failed
#define FSEQ_DECODER_NOT_FSEQ   -5 ///< not an FSEQ V2 file compressed with zstd or zlib
#define FSEQ_DECODER_TOO_LARGE  -6 ///< the uncompressed file would not fit in 4 GB

/// Returns FSEQ_DECODER_OK, one of the negative codes above, or a positive number when the file is damaged
/// (the source line of the check that failed, for diagnosis).
int FseqDecoderRun (c_FseqDecoderIo & Io, const FseqDecoderConfig_t & Config, FseqDecoderStats_t & Stats);
