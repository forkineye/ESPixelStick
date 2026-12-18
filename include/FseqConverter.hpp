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

// Reasons a file is not converted that the converter finds itself. They continue the FSEQ_DECODER_ codes.
#define FSEQ_CONVERT_READ_ONLY   -20 ///< the compressed file is read only, so it cannot be replaced
#define FSEQ_CONVERT_BAD_NAME    -21 ///< the name is too long for the working files, or cannot be opened
#define FSEQ_CONVERT_INTERRUPTED -22 ///< the device was reset during the conversion, several times in a row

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
        CannotConvert,  ///< compressed, and not converted: see the failure code
        Short,          ///< uncompressed, with fewer bytes than its header announces
    };
    /// What a file in the root of the card is to the player. pOutputKB gets the size a compressed sequence will have
    /// once converted, pFailureCode the FSEQ_DECODER_ or FSEQ_CONVERT_ code of a file that cannot be converted, and
    /// pWillRetry whether Run() tries such a file again at the next start (all three may be nullptr).
    static FileState_t GetFileState (const String & FileName, FsFile & File, uint32_t * pOutputKB, int * pFailureCode, bool * pWillRetry = nullptr);
    /// The word the file list carries for a state, nullptr for a file that needs none.
    static const char * GetFileStateName (FileState_t State, int FailureCode);

    /// True for a file in the root of the card that Run() would work on at the next start: an FSEQ V2 file with
    /// compressed frame data that has not failed for good. pOutputKB, when given, gets the size the converted file
    /// will have.
    static bool NeedsConversion (const String & FileName, FsFile & File, uint32_t * pOutputKB = nullptr);
    /// A file of this name was deleted or is being replaced: what is on record about it no longer applies.
    static void ForgetFile (const String & FileName);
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

    Work_t   FindWork (String & FileName);
    void     NoteInterruptedConversion ();
    void     RemoveLeftover (const String & FileName);
    bool     RemoveWorkingFile (const String & FileName, const String & FinalName);
    bool     FinishRename (const String & DoneName);
    bool     ConvertFile (const String & FileName);
    int      ReplaceWithConverted (const String & DoneName, const String & FinalName, bool CompareDates);
    void     ReportFailure (const String & FileName, int Code, bool Record);
    void     PrepareRecord ();
    void     KeepWatchdogFed ();
    void     CopyFileTimes ();

    FsFile   InputFile;
    FsFile   OutputFile;
    String   OutputName;
    String   FinishTriedName;       ///< the complete output that was last offered for finishing in this run
    String   ConvertTriedName;      ///< the sequence Run converted, or tried to, right after such a finish
    uint32_t DirPosition = 0;       ///< how far Run() has come in the root directory: every entry is looked at once
    uint32_t InputBytes = 0;
    uint32_t InputStamp = 0;        ///< modify date and time of the input, as the card stores them
    uint32_t OutputBytes = 0;
    uint32_t NextProgressBytes = 0;
    uint32_t OperationCount = 0;
    uint32_t NumWorkItems = 0;
    uint8_t  ProgressPercent = 0;

}; // c_FseqConverter

#endif // def SUPPORT_FSEQ_CONVERT
