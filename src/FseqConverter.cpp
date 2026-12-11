/*
* FseqConverter.cpp - Turns FSEQ V2 compressed files on the SD card into uncompressed ones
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
*   Sequencers write FSEQ V2 files with the frame data compressed (zstd or
*   zlib). The player needs the frames uncompressed, and decompressing them
*   while playing is out of reach, so the price is paid once: when the SD card
*   starts, before the outputs and the network are up and while the heap is at
*   its largest, each compressed sequence is rewritten uncompressed under the
*   same name.
*
*   For one file "show.fseq":
*     - the output is written to "show.fseq.unpack", allocated up front at its
*       final size (the size is in the header), so a card without the room is
*       found before a byte is written;
*     - a complete output is renamed to "show.fseq.unpacked", and only then
*       replaces "show.fseq";
*     - after a reset, an ".unpack" file is an interrupted conversion and is
*       removed (the compressed file is still there and is converted again), and
*       an ".unpacked" file is complete and gets its final name.
*   A file that cannot be converted is left as it is and noted in a small record
*   on the flash file system, so it is not tried again at every start.
*/

#include "FseqConverter.hpp"

#ifdef SUPPORT_FSEQ_CONVERT

#include <LittleFS.h>

#ifdef ARDUINO_ARCH_ESP8266
extern SdFs sd;
#endif // def ARDUINO_ARCH_ESP8266

static const char TempSuffix[] = ".unpack";
static const char DoneSuffix[] = ".unpacked";
static const char FailureRecord[] = "/fseqconvert.txt";

// History kept in RAM, read back cache and read behind of the decoder. The ESP8266 has about 18 KB free when the
// card starts, of which the zstd tables take 11.5 KB.
#ifdef ARDUINO_ARCH_ESP32
static const FseqDecoderConfig_t DecoderConfig = {65536, 1, 4, 1, 8};
#else
static const FseqDecoderConfig_t DecoderConfig = {2048, 1, 1, 1, 1};
#endif // def ARDUINO_ARCH_ESP32

//-----------------------------------------------------------------------------
// A damaged file, or a compression this firmware does not know, stays that way. The rest may pass.
static bool IsLastingFailure (int Code)
{
    return (Code > 0) || (FSEQ_DECODER_NOT_FSEQ == Code);
} // IsLastingFailure

//-----------------------------------------------------------------------------
static uint32_t HashName (const String & Name)
{
    // FNV-1a
    uint32_t Response = 2166136261u;
    for (uint32_t index = 0; index < Name.length (); index++)
    {
        Response = (Response ^ uint8_t (Name[index])) * 16777619u;
    }
    return Response;
} // HashName

//-----------------------------------------------------------------------------
c_FseqConverter::c_FseqConverter ()
{
    // DEBUG_START;
    memset (FailedThisRun, 0x00, sizeof (FailedThisRun));
    // DEBUG_END;
} // c_FseqConverter

//-----------------------------------------------------------------------------
c_FseqConverter::~c_FseqConverter ()
{
    // DEBUG_START;
    // DEBUG_END;
} // ~c_FseqConverter

//-----------------------------------------------------------------------------
uint32_t c_FseqConverter::Run ()
{
    // DEBUG_START;

    uint32_t Response = 0;
    String   FileName;
    Work_t   Work;

    // Nothing else uses the card yet: this runs from the card start, before the outputs, the inputs and the network.
    while (Work_t::None != (Work = FindWork (FileName)))
    {
        FeedWDT ();
        ++NumWorkItems;
        if (Work_t::RemoveLeftover == Work)
        {
            logcon (String (F ("Removing the interrupted conversion '")) + FileName + "'");
            FileMgr.DeleteSdFile (FileName);
        }
        else if (Work_t::FinishRename == Work)
        {
            String FinalName = FileName.substring (0, FileName.length () - strlen (DoneSuffix));
            logcon (String (F ("Finishing the conversion of '")) + FinalName + "'");
            FileMgr.RenameSdFile (FileName, FinalName);
            ++Response;
        }
        else if (ConvertFile (FileName))
        {
            ++Response;
        }
    }

    // DEBUG_END;
    return Response;
} // Run

//-----------------------------------------------------------------------------
/* Find the next thing to do in the root of the card. The directory is walked from the start every time, since the
   work changes it.
*/
c_FseqConverter::Work_t c_FseqConverter::FindWork (String & FileName)
{
    // DEBUG_START;

    Work_t Response = Work_t::None;
    char   EntryName[256];
    FsFile Root;
    FsFile Entry;

    do // once
    {
        ESP_SD.chdir ();
        if (!Root.open ("/", O_READ))
        {
            logcon (F ("ERROR: Could not open the SD card to look for compressed sequences."));
            break;
        }

        while ((Work_t::None == Response) && Entry.openNext (&Root, O_READ))
        {
            FeedWDT ();
            if (!Entry.isDirectory () && !Entry.isHidden ())
            {
                memset (EntryName, 0x00, sizeof (EntryName));
                Entry.getName (EntryName, sizeof (EntryName) - 1);
                FileName = String (EntryName);
                String LowerName = FileName;
                LowerName.toLowerCase ();

                if (LowerName.endsWith (TempSuffix))
                {
                    Response = Work_t::RemoveLeftover;
                }
                else if (LowerName.endsWith (DoneSuffix))
                {
                    Response = Work_t::FinishRename;
                }
                else
                {
                    int         FailureCode = FSEQ_DECODER_OK;
                    FileState_t State       = GetFileState (FileName, Entry, nullptr, &FailureCode);
                    // no room, no memory and card errors may not last: such a file is tried again at every start
                    bool        TryAgain    = (FileState_t::CannotConvert == State) && !IsLastingFailure (FailureCode);
                    if ((FileState_t::WaitsForConversion == State) || TryAgain)
                    {
                        bool     Failed = false;
                        uint32_t Hash   = HashName (FileName);
                        for (uint8_t index = 0; index < NumFailedThisRun; index++)
                        {
                            Failed |= (FailedThisRun[index] == Hash);
                        }
                        // a run stops converting once its list of failures is full: every file is tried at most once per run
                        if (!Failed && (NumFailedThisRun < FSEQ_CONVERT_MAX_FAILURES))
                        {
                            Response = Work_t::Convert;
                        }
                    }
                }
            }
            Entry.close ();
        }
        Root.close ();
    } while (false);

    // DEBUG_END;
    return Response;
} // FindWork

//-----------------------------------------------------------------------------
bool c_FseqConverter::NeedsConversion (const String & FileName, FsFile & File, uint32_t * pOutputKB)
{
    return FileState_t::WaitsForConversion == GetFileState (FileName, File, pOutputKB, nullptr);
} // NeedsConversion

//-----------------------------------------------------------------------------
// The first 32 bytes say it all: "PSEQ", the version, the compression type in the low half of byte 20, and the
// figures the size of the frame data follows from.
c_FseqConverter::FileState_t c_FseqConverter::GetFileState (const String & FileName, FsFile & File, uint32_t * pOutputKB, int * pFailureCode)
{
    // DEBUG_START;

    FileState_t Response = FileState_t::NotASequence;
    uint8_t     Header[32];
    int         FailureCode = FSEQ_DECODER_OK;

    do // once
    {
        String LowerName = FileName;
        LowerName.toLowerCase ();
        if (!LowerName.endsWith (String (CN_Dotfseq)))
        {
            break;
        }

        if (!File.seekSet (0) || (sizeof (Header) != File.read (Header, sizeof (Header))) || (0 != memcmp (Header, "PSEQ", 4)))
        {
            break;
        }

        // other versions are for the player to judge
        Response = FileState_t::Ready;
        if (2 != Header[7])
        {
            break;
        }

        uint64_t DataOffset      = uint32_t (Header[4]) | (uint32_t (Header[5]) << 8);
        uint64_t Channels        = uint32_t (Header[10]) | (uint32_t (Header[11]) << 8) | (uint32_t (Header[12]) << 16) | (uint32_t (Header[13]) << 24);
        uint64_t Frames          = uint32_t (Header[14]) | (uint32_t (Header[15]) << 8) | (uint32_t (Header[16]) << 16) | (uint32_t (Header[17]) << 24);
        uint8_t  CompressionType = Header[20] & 0x0F;

        if (0 == CompressionType)
        {
            if (File.fileSize () < DataOffset + (Channels * Frames))
            {
                Response = FileState_t::Short;
            }
            break;
        }

        if (nullptr != pOutputKB)
        {
            *pOutputKB = uint32_t ((Channels * Frames) / 1024);
        }

        if (CompressionType > 2)
        {
            // a compression this firmware does not know
            Response    = FileState_t::CannotConvert;
            FailureCode = FSEQ_DECODER_NOT_FSEQ;
            break;
        }

        Response = HasFailedBefore (FileName, uint32_t (File.fileSize ()), &FailureCode) ? FileState_t::CannotConvert : FileState_t::WaitsForConversion;
    } while (false);

    if (nullptr != pFailureCode)
    {
        *pFailureCode = FailureCode;
    }

    // DEBUG_END;
    return Response;
} // GetFileState

//-----------------------------------------------------------------------------
const char * c_FseqConverter::GetFileStateName (FileState_t State, int FailureCode)
{
    const char * Response = nullptr;

    if (FileState_t::WaitsForConversion == State)
    {
        Response = "convert";
    }
    else if (FileState_t::Short == State)
    {
        Response = "short";
    }
    else if (FileState_t::CannotConvert == State)
    {
        if (FSEQ_DECODER_NO_ROOM == FailureCode)        { Response = "noroom"; }
        else if (FSEQ_DECODER_NO_MEMORY == FailureCode) { Response = "memory"; }
        else if (FSEQ_DECODER_IO_ERROR == FailureCode)  { Response = "carderror"; }
        else if (FSEQ_DECODER_NOT_FSEQ == FailureCode)  { Response = "unsupported"; }
        else                                            { Response = "damaged"; }
    }

    return Response;
} // GetFileStateName

//-----------------------------------------------------------------------------
bool c_FseqConverter::ConvertFile (const String & FileName)
{
    // DEBUG_START;

    bool               Response = false;
    int                Result   = FSEQ_DECODER_IO_ERROR;
    FseqDecoderStats_t Stats;
    uint32_t           StartTime = millis ();

    do // once
    {
        ESP_SD.chdir ();
        if (!InputFile.open (FileName.c_str (), O_RDONLY))
        {
            logcon (String (F ("ERROR: Could not open '")) + FileName + "'");
            break;
        }
        InputBytes        = uint32_t (InputFile.fileSize ());
        OutputName        = FileName + TempSuffix;
        OutputBytes       = 0;
        NextProgressBytes = 0;
        ProgressPercent   = 0;
        logcon (String (F ("Converting the compressed sequence '")) + FileName + F ("' (") + String (InputBytes / 1024) + F (" KB)"));

        // With too little memory for the full history, a smaller one still works, only slower.
        FseqDecoderConfig_t Config = DecoderConfig;
        Result = FseqDecoderRun (*this, Config, Stats);
        while ((FSEQ_DECODER_NO_MEMORY == Result) && (Config.ringBytes > 512))
        {
            Config.ringBytes /= 2;
            Config.histSlots  = 1;
            Config.inSectors  = 1;
            if (OutputFile.isOpen ()) { OutputFile.close (); }
            Result = FseqDecoderRun (*this, Config, Stats);
        }

        if (FSEQ_DECODER_OK == Result)
        {
            CopyFileTimes ();
        }
        if (OutputFile.isOpen ()) { OutputFile.close (); }
        InputFile.close ();

        if (FSEQ_DECODER_OK != Result)
        {
            break;
        }

        // complete: mark it so, then let it take the place of the compressed file
        String DoneName = FileName + DoneSuffix;
        ESP_SD.remove (DoneName.c_str ());
        if (!ESP_SD.rename (OutputName.c_str (), DoneName.c_str ()))
        {
            Result = FSEQ_DECODER_IO_ERROR;
            break;
        }
        FileMgr.RenameSdFile (DoneName, FileName);
        logcon (String ("'") + FileName + F ("' converted: ") + String (Stats.outBytes / 1024) + F (" KB in ") + String ((millis () - StartTime) / 1000) + F (" seconds"));
        Response = true;
    } while (false);

    if (!Response)
    {
        if (InputFile.isOpen ()) { InputFile.close (); }
        if (OutputFile.isOpen ()) { OutputFile.close (); }
        ESP_SD.remove (OutputName.c_str ());

        String Reason;
        if (FSEQ_DECODER_NO_ROOM == Result)
        {
            Reason = String (F ("the SD card does not have ")) + String (OutputBytes / 1024) + F (" KB of free space in one piece");
        }
        else if (FSEQ_DECODER_NO_MEMORY == Result)
        {
            Reason = F ("not enough memory");
        }
        else if (FSEQ_DECODER_IO_ERROR == Result)
        {
            Reason = F ("the SD card reported an error");
        }
        else
        {
            Reason = String (F ("the file is damaged (check ")) + String (Result) + ")";
        }
        logcon (String (CN_stars) + F ("Cannot convert '") + FileName + F ("': ") + Reason + CN_stars);
        RecordFailure (FileName, InputBytes, Result);
    }

    // DEBUG_END;
    return Response;
} // ConvertFile

//-----------------------------------------------------------------------------
/* The record has one line per file that could not be converted: size, reason code and name, separated by tabs.
   A file under the same name with another size is a new upload and gets its chance.
*/
bool c_FseqConverter::HasFailedBefore (const String & FileName, uint32_t FileSize, int * pFailureCode)
{
    // DEBUG_START;

    bool Response = false;

    File Record = LittleFS.open (FailureRecord, "r");
    if (Record)
    {
        while (Record.available ())
        {
            String Line = Record.readStringUntil ('\n');
            int    Tab1 = Line.indexOf ('\t');
            int    Tab2 = Line.indexOf ('\t', Tab1 + 1);
            if ((Tab1 > 0) && (Tab2 > Tab1))
            {
                String Name = Line.substring (Tab2 + 1);
                Name.trim ();
                // the newest line about a file is the one that counts
                if (Name.equals (FileName) && (uint32_t (Line.substring (0, Tab1).toInt ()) == FileSize))
                {
                    Response = true;
                    if (nullptr != pFailureCode)
                    {
                        *pFailureCode = int (Line.substring (Tab1 + 1, Tab2).toInt ());
                    }
                }
            }
        }
        Record.close ();
    }

    // DEBUG_END;
    return Response;
} // HasFailedBefore

//-----------------------------------------------------------------------------
void c_FseqConverter::RecordFailure (const String & FileName, uint32_t FileSize, int Code)
{
    // DEBUG_START;

    if (NumFailedThisRun < FSEQ_CONVERT_MAX_FAILURES)
    {
        FailedThisRun[NumFailedThisRun++] = HashName (FileName);
    }

    // Lines about files that are gone, or were uploaded again, are dropped by starting the record over when it grows.
    File Existing = LittleFS.open (FailureRecord, "r");
    bool StartOver = Existing && (Existing.size () > 2048);
    if (Existing) { Existing.close (); }

    // a file that fails the same way again is in the record already
    int  RecordedCode = FSEQ_DECODER_OK;
    bool Known        = !StartOver && HasFailedBefore (FileName, FileSize, &RecordedCode) && (RecordedCode == Code);

    if (!Known)
    {
        File Record = LittleFS.open (FailureRecord, StartOver ? "w" : "a");
        if (Record)
        {
            Record.print (String (FileSize) + '\t' + String (Code) + '\t' + FileName + '\n');
            Record.close ();
        }
    }

    // DEBUG_END;
} // RecordFailure

//-----------------------------------------------------------------------------
/* The converted file is the same sequence, so it keeps the dates of the file it replaces. The dates of the
   conversion itself would say nothing: the clock is not set yet when the card starts.
*/
void c_FseqConverter::CopyFileTimes ()
{
    // DEBUG_START;

    uint16_t Date = 0;
    uint16_t Time = 0;

    // a file that never had a valid date is refused here, which leaves the output as it is
    if (InputFile.getCreateDateTime (&Date, &Time))
    {
        OutputFile.timestamp (T_CREATE, FS_YEAR (Date), FS_MONTH (Date), FS_DAY (Date), FS_HOUR (Time), FS_MINUTE (Time), FS_SECOND (Time));
    }
    if (InputFile.getModifyDateTime (&Date, &Time))
    {
        OutputFile.timestamp (T_WRITE | T_ACCESS, FS_YEAR (Date), FS_MONTH (Date), FS_DAY (Date), FS_HOUR (Time), FS_MINUTE (Time), FS_SECOND (Time));
    }

    // DEBUG_END;
} // CopyFileTimes

//-----------------------------------------------------------------------------
void c_FseqConverter::KeepWatchdogFed ()
{
    if (0 == (++OperationCount & 0x1F))
    {
        FeedWDT ();
    }
} // KeepWatchdogFed

//-----------------------------------------------------------------------------
uint32_t c_FseqConverter::InputSize ()
{
    return InputBytes;
} // InputSize

//-----------------------------------------------------------------------------
bool c_FseqConverter::ReadInput (uint32_t Sector, uint32_t Count, uint8_t * Buffer)
{
    // the last sectors of a file may be short: the decoder never looks past the file size
    memset (Buffer, 0x00, size_t (Count) << 9);
    bool Response = InputFile.seekSet (uint64_t (Sector) << 9) && (InputFile.read (Buffer, size_t (Count) << 9) >= 0);
    KeepWatchdogFed ();
    return Response;
} // ReadInput

//-----------------------------------------------------------------------------
bool c_FseqConverter::BeginOutput (uint32_t TotalBytes)
{
    // DEBUG_START;

    bool Response = false;

    OutputBytes       = TotalBytes;
    NextProgressBytes = TotalBytes / 10;
    FeedWDT ();
    ESP_SD.chdir ();
    ESP_SD.remove (OutputName.c_str ());
    if (OutputFile.open (OutputName.c_str (), O_RDWR | O_CREAT | O_TRUNC))
    {
        // One piece of the final size: tells now whether the card has the room, and lets the history be read back
        // without walking the cluster chain.
        Response = OutputFile.preAllocate (TotalBytes);
    }
    FeedWDT ();

    // DEBUG_END;
    return Response;
} // BeginOutput

//-----------------------------------------------------------------------------
bool c_FseqConverter::WriteOutput (uint32_t Position, const uint8_t * Data, uint32_t Size)
{
    bool Response = true;

    if (OutputFile.curPosition () != Position)
    {
        Response = OutputFile.seekSet (Position);
    }
    Response = Response && (Size == OutputFile.write (Data, Size));
    KeepWatchdogFed ();

    if (Response && (Position + Size >= NextProgressBytes) && (ProgressPercent < 90))
    {
        ProgressPercent   += 10;
        NextProgressBytes += OutputBytes / 10;
        logcon (String (ProgressPercent) + "%");
    }

    return Response;
} // WriteOutput

//-----------------------------------------------------------------------------
bool c_FseqConverter::ReadOutput (uint32_t Sector, uint32_t Count, uint8_t * Buffer)
{
    int  NumBytes = int (Count << 9);
    bool Response = OutputFile.seekSet (uint64_t (Sector) << 9) && (NumBytes == OutputFile.read (Buffer, size_t (NumBytes)));
    KeepWatchdogFed ();
    return Response;
} // ReadOutput

//-----------------------------------------------------------------------------
void * c_FseqConverter::Alloc (size_t Size)
{
    return malloc (Size);
} // Alloc

//-----------------------------------------------------------------------------
void c_FseqConverter::Release (void * Memory)
{
    free (Memory);
} // Release

#endif // def SUPPORT_FSEQ_CONVERT
