#pragma once
/*
* FseqConverter.hpp - Turns FSEQ V2 compressed files on the SD card into uncompressed ones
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
*/

#include "ESPixelStick.h"
#include "FileMgr.hpp"

#ifdef SUPPORT_FSEQ_CONVERT

#include "FseqDecoder.hpp"

class c_FseqConverter : public c_FseqDecoderIo
{
public:
    c_FseqConverter ();
    virtual ~c_FseqConverter ();

    /// Convert every compressed sequence in the root of the SD card. Returns the number of files converted.
    uint32_t Run ();
    /// True when Run() changed the card or found a file it could not convert: the file list is out of date then.
    bool     DidWork () { return 0 != NumWorkItems; }

    enum class FileState_t : uint8_t
    {
        NotASequence,
        Ready,          ///< the player can use it
        WaitsForConversion,
        CannotConvert,  ///< compressed, and a conversion failed: see the failure code
        Short,          ///< uncompressed, with fewer bytes than its header announces
    };
    /// What a file in the root of the card is to the player. pOutputKB gets the size a compressed sequence will have
    /// once converted, pFailureCode the FSEQ_DECODER_ code of the failed conversion (both may be nullptr).
    static FileState_t GetFileState (const String & FileName, FsFile & File, uint32_t * pOutputKB, int * pFailureCode);
    /// The word the file list carries for a state, nullptr for a file that needs none.
    static const char * GetFileStateName (FileState_t State, int FailureCode);

    /// True for a file in the root of the card that Run() would convert: an FSEQ V2 file with compressed frame data
    /// that has not failed before. pOutputKB, when given, gets the size the converted file will have.
    static bool NeedsConversion (const String & FileName, FsFile & File, uint32_t * pOutputKB = nullptr);
    void     GetDriverName (String & value) { value = F ("FseqConv"); }

    // c_FseqDecoderIo
    uint32_t InputSize () override;
    bool     ReadInput (uint32_t Sector, uint32_t Count, uint8_t * Buffer) override;
    bool     BeginOutput (uint32_t TotalBytes) override;
    bool     WriteOutput (uint32_t Position, const uint8_t * Data, uint32_t Size) override;
    bool     ReadOutput (uint32_t Sector, uint32_t Count, uint8_t * Buffer) override;
    void *   Alloc (size_t Size) override;
    void     Release (void * Memory) override;

private:
    enum class Work_t : uint8_t
    {
        None,
        RemoveLeftover, ///< an output a reset interrupted
        FinishRename,   ///< a complete output that did not get its final name
        Convert,
    };

#   define FSEQ_CONVERT_MAX_FAILURES 8

    Work_t   FindWork (String & FileName);
    bool     ConvertFile (const String & FileName);
    static bool HasFailedBefore (const String & FileName, uint32_t FileSize, int * pFailureCode);
    void     RecordFailure (const String & FileName, uint32_t FileSize, int Code);
    void     KeepWatchdogFed ();
    void     CopyFileTimes ();

    FsFile   InputFile;
    FsFile   OutputFile;
    String   OutputName;
    uint32_t InputBytes = 0;
    uint32_t OutputBytes = 0;
    uint32_t NextProgressBytes = 0;
    uint32_t OperationCount = 0;
    uint32_t NumWorkItems = 0;
    uint32_t FailedThisRun[FSEQ_CONVERT_MAX_FAILURES]; ///< name hashes: a file is tried once per run even if the record cannot be written
    uint8_t  NumFailedThisRun = 0;
    uint8_t  ProgressPercent = 0;

protected:

}; // c_FseqConverter

#endif // def SUPPORT_FSEQ_CONVERT
