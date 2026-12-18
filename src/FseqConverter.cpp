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
*       final size (the size is in the header) and in one piece, so a card
*       without the room is found before a byte is written;
*     - a complete output is renamed to "show.fseq.unpacked", and only then
*       replaces "show.fseq";
*     - after a reset, an ".fseq.unpack" file is an interrupted conversion and
*       is removed (the compressed file is still there and is converted again),
*       and an ".fseq.unpacked" file is complete and gets its final name.
*
*   Two small files on the flash file system keep this from repeating forever:
*     - a record of the files that could not be converted, one line each. A
*       damaged file is not tried again. A card error is tried again a few
*       times. A card without room, or too little memory, is tried again at
*       every start, since both fail before anything is written. The record
*       starts over with new firmware, and a file loses its line when it is
*       deleted or uploaded again.
*     - a marker that names the file being converted. A marker found at start
*       means the device was reset during that conversion, which goes on the
*       record with a count (a power cycle counts half). After three such
*       resets, or six power cycles, the file is not tried again, so one file
*       cannot keep the device from starting.
*
*   The root directory is walked once per start. Every entry gets one look, so
*   a file that cannot be removed or renamed is reported and left behind.
*/

#include "FseqConverter.hpp"

#ifdef SUPPORT_FSEQ_CONVERT

#include <LittleFS.h>
#ifdef ARDUINO_ARCH_ESP32
#   include <sys/stat.h>
#endif // def ARDUINO_ARCH_ESP32

#ifdef ARDUINO_ARCH_ESP8266
extern SdFs sd;
#endif // def ARDUINO_ARCH_ESP8266

static const char TempSuffix[]         = ".unpack";
static const char DoneSuffix[]         = ".unpacked";
static const char FailureRecord[]      = "/fseqconvert.txt";
static const char FailureRecordTemp[]  = "/fseqconvert.tmp";
static const char ProgressMarker[]     = "/fseqconvert.run";
static const char BuildLinePrefix[]    = "build\t";
static const uint32_t RecordTidyBytes     = 2048; ///< above this size the lines about files that are gone are dropped
static const uint32_t InterruptedLimit    = 6;    ///< count at which a file whose conversion keeps failing by card error or reset is given up
static const uint32_t ResetWeight         = 2;    ///< what a card error, or a reset by a watchdog or an exception, adds to that count: three of them reach the limit
static const uint32_t PowerCycleWeight    = 1;    ///< what a power cycle or the reset button adds: six of them reach the limit
static const uint32_t MaxRecordLineLength = 400;  ///< more than any line the converter writes
static const uint32_t MaxNameLength       = 255;  ///< of a file on the card

// History kept in RAM, read back cache and read behind of the decoder. The ESP8266 has about 18 KB free when the
// card starts, of which the zstd decoder takes about 12.5 KB with its smallest history.
#ifdef ARDUINO_ARCH_ESP32
static const FseqDecoderConfig_t DecoderConfig = {65536, 1, 4, 1, 8};
#else
static const FseqDecoderConfig_t DecoderConfig = {2048, 1, 1, 1, 1};
#endif // def ARDUINO_ARCH_ESP32

// One line of the record, and the only line of the marker: size, modify stamp, code, count and name, separated by
// tabs. A file under the same name with another size or date is another file.
struct RecordLine_t
{
    uint32_t Size  = 0;
    uint32_t Stamp = 0;
    int      Code  = FSEQ_DECODER_OK;
    uint32_t Count = 0;
    String   Name;
};

// -1: not looked at yet, 0: nothing on record, 1: there are lines. Saves reading the flash for every file in a list.
static int8_t RecordState = -1;

//-----------------------------------------------------------------------------
static bool ParseRecordLine (const String & Line, RecordLine_t & Parsed)
{
    bool Response = false;
    int  Tab1     = Line.indexOf ('\t');
    int  Tab2     = (Tab1 > 0) ? Line.indexOf ('\t', Tab1 + 1) : -1;
    int  Tab3     = (Tab2 > 0) ? Line.indexOf ('\t', Tab2 + 1) : -1;
    int  Tab4     = (Tab3 > 0) ? Line.indexOf ('\t', Tab3 + 1) : -1;

    if (Tab4 > 0)
    {
        const char * Text = Line.c_str ();
        Parsed.Size  = uint32_t (strtoul (Text, nullptr, 10));
        Parsed.Stamp = uint32_t (strtoul (Text + Tab1 + 1, nullptr, 10));
        Parsed.Code  = int (strtol (Text + Tab2 + 1, nullptr, 10));
        Parsed.Count = uint32_t (strtoul (Text + Tab3 + 1, nullptr, 10));
        Parsed.Name  = Line.substring (Tab4 + 1);
        Response     = true;
    }

    return Response;
} // ParseRecordLine

//-----------------------------------------------------------------------------
// The next line of a record file. False at the end, and when the file gives nothing more although it claims to have
// more (a read error): a loop over the lines always ends.
static bool ReadRecordLine (fs::File & Record, String & Line)
{
    bool Response = false;

    Line = emptyString;
    if (Record.available ())
    {
        size_t Before = Record.position ();
        // a line that lost its end must not wait for more
        Record.setTimeout (0);
        Line     = Record.readStringUntil ('\n');
        Response = (Record.position () != Before) && (Line.length () <= MaxRecordLineLength);
    }

    return Response;
} // ReadRecordLine

//-----------------------------------------------------------------------------
static String FormatRecordLine (const String & FileName, uint32_t Size, uint32_t Stamp, int Code, uint32_t Count)
{
    return String (Size) + '\t' + String (Stamp) + '\t' + String (Code) + '\t' + String (Count) + '\t' + FileName + '\n';
} // FormatRecordLine

//-----------------------------------------------------------------------------
// Modify date and time of a file, the way the card stores them
static uint32_t GetFileStamp (FsFile & File)
{
    uint32_t Response = 0;
    uint16_t Date     = 0;
    uint16_t Time     = 0;

    if (File.getModifyDateTime (&Date, &Time))
    {
        Response = (uint32_t (Date) << 16) | Time;
    }

    return Response;
} // GetFileStamp

//-----------------------------------------------------------------------------
// Is a file on the flash file system? LittleFS.exists finds out by opening the file, and the ESP32 core logs every
// open of a missing file as an error. The record and the marker are missing most of the time, so that would be two
// error lines at every start with nothing wrong.
static bool FlashFileIsThere (const char * FileName)
{
    bool Response = false;

#ifdef ARDUINO_ARCH_ESP32
    struct stat Info;
    String      Path = String (F ("/littlefs")) + FileName;
    Response = (0 == stat (Path.c_str (), &Info));
#else
    Response = LittleFS.exists (FileName);
#endif // def ARDUINO_ARCH_ESP32

    return Response;
} // FlashFileIsThere

//-----------------------------------------------------------------------------
static bool RecordHasLines ()
{
    if (RecordState < 0)
    {
        RecordState = 0;
        if (FlashFileIsThere (FailureRecord))
        {
            fs::File Record = LittleFS.open (FailureRecord, "r");
            if (Record)
            {
                RecordState = (Record.size () > 0) ? 1 : 0;
                Record.close ();
            }
        }
    }

    return RecordState > 0;
} // RecordHasLines

//-----------------------------------------------------------------------------
// The newest line of a file (the marker or the record) about this file
static bool FindRecordLine (const char * RecordName, const String & FileName, uint32_t Size, uint32_t Stamp, RecordLine_t & Found)
{
    bool Response = false;

    if (FlashFileIsThere (RecordName))
    {
        fs::File Record = LittleFS.open (RecordName, "r");
        if (Record)
        {
            RecordLine_t Parsed;
            String       Line;
            while (ReadRecordLine (Record, Line))
            {
                if (ParseRecordLine (Line, Parsed) && (Parsed.Size == Size) && (Parsed.Stamp == Stamp) && Parsed.Name.equals (FileName))
                {
                    Found    = Parsed;
                    Response = true;
                }
            }
            Record.close ();
        }
    }

    return Response;
} // FindRecordLine

//-----------------------------------------------------------------------------
static bool FindFailure (const String & FileName, uint32_t Size, uint32_t Stamp, RecordLine_t & Found)
{
    return RecordHasLines () && FindRecordLine (FailureRecord, FileName, Size, Stamp, Found);
} // FindFailure

//-----------------------------------------------------------------------------
// Card errors and resets are counted: both may pass, and both may cost a whole conversion (or a start) every time.
static bool IsCountedFailure (int Code)
{
    return (FSEQ_DECODER_IO_ERROR == Code) || (FSEQ_CONVERT_INTERRUPTED == Code);
} // IsCountedFailure

//-----------------------------------------------------------------------------
// A damaged file stays damaged. A card without room or too little memory costs nothing to find out again. A card
// error or a reset gets a few starts.
static bool WillTryAgain (int Code, uint32_t Count)
{
    bool Response = false;

    if ((FSEQ_DECODER_NO_ROOM == Code) || (FSEQ_DECODER_NO_MEMORY == Code))
    {
        Response = true;
    }
    else if (IsCountedFailure (Code))
    {
        // one count for both, in the same steps
        Response = (Count < InterruptedLimit);
    }

    return Response;
} // WillTryAgain

//-----------------------------------------------------------------------------
static void AddFailure (const String & FileName, uint32_t Size, uint32_t Stamp, int Code, uint32_t Weight = ResetWeight)
{
    RecordLine_t Known;
    uint32_t     Count     = IsCountedFailure (Code) ? Weight : 0;
    bool         WriteLine = true;

    if (FindFailure (FileName, Size, Stamp, Known))
    {
        // The count of the card errors and resets of a file is carried along whatever else happens to it in
        // between. A file that fails again in a way that is not counted is on record already.
        Count     = Known.Count + (IsCountedFailure (Code) ? Weight : 0);
        WriteLine = IsCountedFailure (Code) || (Known.Code != Code);
        if (IsCountedFailure (Code) && (Known.Count >= InterruptedLimit))
        {
            // Given up already. A failure that comes back at every start, like a compressed file that cannot be
            // removed, must not add a line each time: the record would grow without end.
            Count     = Known.Count;
            WriteLine = (Known.Code != Code);
        }
    }

    if (WriteLine)
    {
        bool     IsNew  = !FlashFileIsThere (FailureRecord);
        fs::File Record = LittleFS.open (FailureRecord, "a");
        if (Record)
        {
            if (IsNew || (0 == Record.size ()))
            {
                // the firmware the record belongs to
                Record.print (String (BuildLinePrefix) + String (ConstConfig.BuildDate) + '\n');
            }
            Record.print (FormatRecordLine (FileName, Size, Stamp, Code, Count));
            Record.close ();
            RecordState = 1;
        }
    }
} // AddFailure

//-----------------------------------------------------------------------------
/* Write the record again without some of its lines: those about one file (pForgetName), or those about files that
   are not on the card any more as the record knows them (nullptr; the card must be free to use).
*/
static void RewriteRecord (const String * pForgetName)
{
    fs::File Record = LittleFS.open (FailureRecord, "r");
    fs::File Copy   = LittleFS.open (FailureRecordTemp, "w");

    if (Record && Copy)
    {
        RecordLine_t Parsed;
        String       Line;
        while (ReadRecordLine (Record, Line))
        {
            bool Keep = Line.startsWith (BuildLinePrefix);
            if (ParseRecordLine (Line, Parsed))
            {
                if (nullptr != pForgetName)
                {
                    Keep = !Parsed.Name.equals (*pForgetName);
                }
                else
                {
                    FsFile OnCard;
                    Keep = OnCard.open (Parsed.Name.c_str (), O_RDONLY) && (OnCard.fileSize () == Parsed.Size) && (GetFileStamp (OnCard) == Parsed.Stamp);
                    OnCard.close ();
                }
            }
            if (Keep)
            {
                Copy.print (Line + '\n');
            }
            FeedWDT ();
        }
        Record.close ();
        Copy.close ();
        LittleFS.remove (FailureRecord);
        LittleFS.rename (FailureRecordTemp, FailureRecord);
    }
    else
    {
        if (Record)
        {
            Record.close ();
        }
        if (Copy)
        {
            Copy.close ();
        }
    }
    RecordState = -1;
} // RewriteRecord

//-----------------------------------------------------------------------------
c_FseqConverter::c_FseqConverter ()
{
    // DEBUG_START;
    // DEBUG_END;
} // c_FseqConverter

//-----------------------------------------------------------------------------
c_FseqConverter::~c_FseqConverter ()
{
    // DEBUG_START;
    // DEBUG_END;
} // ~c_FseqConverter

//-----------------------------------------------------------------------------
void c_FseqConverter::ForgetFile (const String & FileName)
{
    // DEBUG_START;

    if (RecordHasLines ())
    {
        String Name = FileName;
        while (Name.startsWith ("/"))
        {
            Name.remove (0, 1);
        }

        // is there a line to drop? The record is written only then.
        bool     Listed = false;
        fs::File Record = LittleFS.open (FailureRecord, "r");
        if (Record)
        {
            RecordLine_t Parsed;
            String       Line;
            while (!Listed && ReadRecordLine (Record, Line))
            {
                Listed = ParseRecordLine (Line, Parsed) && Parsed.Name.equals (Name);
            }
            Record.close ();
        }

        if (Listed)
        {
            RewriteRecord (&Name);
        }
    }

    // DEBUG_END;
} // ForgetFile

//-----------------------------------------------------------------------------
/* The record belongs to the firmware that wrote it: new firmware may convert what the old one could not, so it
   starts with an empty record. A record that has grown loses the lines about files that are gone.
*/
void c_FseqConverter::PrepareRecord ()
{
    // DEBUG_START;

    if (FlashFileIsThere (FailureRecord))
    {
        bool     SameBuild  = false;
        uint32_t RecordSize = 0;
        fs::File Record     = LittleFS.open (FailureRecord, "r");
        if (Record)
        {
            RecordSize = uint32_t (Record.size ());
            String FirstLine;
            ReadRecordLine (Record, FirstLine);
            SameBuild = FirstLine.equals (String (BuildLinePrefix) + String (ConstConfig.BuildDate));
            Record.close ();
        }

        if (!SameBuild)
        {
            // (an empty record is from no firmware at all)
            logcon (F ("New firmware: sequences that could not be converted before are tried again."));
            LittleFS.remove (FailureRecord);
            if (FlashFileIsThere (ProgressMarker))
            {
                LittleFS.remove (ProgressMarker);
            }
        }
        else if (RecordSize > RecordTidyBytes)
        {
            ESP_SD.chdir ();
            RewriteRecord (nullptr);
        }
        RecordState = -1;
    }

    // DEBUG_END;
} // PrepareRecord

//-----------------------------------------------------------------------------
/* A marker that is still there names the file whose conversion the last start did not get to finish. A reset by a
   watchdog or an exception is the file's doing as far as anybody can tell, and is counted on the record, where no
   other file can touch the count. Power that went away, or the reset button, is most likely somebody who did not
   wait, but it is also how a supply that dips during card writes shows, and the only way out of a conversion that
   hangs: it counts as well, at half the weight.
*/
void c_FseqConverter::NoteInterruptedConversion ()
{
    // DEBUG_START;

    if (FlashFileIsThere (ProgressMarker))
    {
        RecordLine_t Marker;
        bool         HaveMarker = false;
        fs::File     MarkerFile = LittleFS.open (ProgressMarker, "r");
        if (MarkerFile)
        {
            String Line;
            HaveMarker = ReadRecordLine (MarkerFile, Line) && ParseRecordLine (Line, Marker);
            MarkerFile.close ();
        }
        LittleFS.remove (ProgressMarker);

#ifdef ARDUINO_ARCH_ESP8266
        uint32_t Reason     = ESP.getResetInfoPtr ()->reason;
        bool     PowerCycle = (REASON_DEFAULT_RST == Reason) || (REASON_EXT_SYS_RST == Reason);
#else
        esp_reset_reason_t Reason     = esp_reset_reason ();
        bool               PowerCycle = (ESP_RST_POWERON == Reason) || (ESP_RST_EXT == Reason);
#endif // def ARDUINO_ARCH_ESP8266

        if (HaveMarker)
        {
            logcon (String (CN_stars) + F ("The device was reset while converting '") + Marker.Name + "'" + CN_stars);
            AddFailure (Marker.Name, Marker.Size, Marker.Stamp, FSEQ_CONVERT_INTERRUPTED, PowerCycle ? PowerCycleWeight : ResetWeight);
        }
    }

    // DEBUG_END;
} // NoteInterruptedConversion

//-----------------------------------------------------------------------------
uint32_t c_FseqConverter::Run ()
{
    // DEBUG_START;

    uint32_t Response = 0;
    String   FileName;
    Work_t   Work;

    // Nothing else uses the card yet: this runs from the card start, before the outputs, the inputs and the network.
    PrepareRecord ();
    NoteInterruptedConversion ();
    DirPosition = 0;
    FinishTriedName  = emptyString;
    ConvertTriedName = emptyString;
    while (Work_t::None != (Work = FindWork (FileName)))
    {
        FeedWDT ();
        ++NumWorkItems;
        if (Work_t::RemoveLeftover == Work)
        {
            RemoveLeftover (FileName);
        }
        else if (Work_t::FinishRename == Work)
        {
            if (FinishRename (FileName))
            {
                ++Response;

                // What is under the final name now may be a compressed file of its own: a newer upload that the
                // output did not belong to. The walk may be past it already, so it is converted here.
                String FinalName = FileName.substring (0, FileName.length () - strlen (DoneSuffix));
                FsFile Final;
                bool   Waits = false;
                ESP_SD.chdir ();
                if (Final.open (FinalName.c_str (), O_RDONLY))
                {
                    bool        WillRetry = false;
                    FileState_t State     = GetFileState (FinalName, Final, nullptr, nullptr, &WillRetry);
                    Waits = (FileState_t::WaitsForConversion == State) || WillRetry;
                    if (Waits)
                    {
                        InputBytes = uint32_t (Final.fileSize ());
                        InputStamp = GetFileStamp (Final);
                    }
                    Final.close ();
                }
                if (Waits)
                {
                    // one try per run, here or when the walk comes to the file
                    ConvertTriedName = FinalName;
                    if (ConvertFile (FinalName))
                    {
                        ++Response;
                    }
                }
            }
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
/* Find the next thing to do in the root of the card. The walk goes on where the last call stopped, with the
   directory closed in between since the work changes it. Every entry is looked at once per run: whatever goes wrong
   with a file, the run moves on and ends.
*/
c_FseqConverter::Work_t c_FseqConverter::FindWork (String & FileName)
{
    // DEBUG_START;

    Work_t Response = Work_t::None;
    char   EntryName[MaxNameLength + 1];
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

        if ((0 != DirPosition) && !Root.seekSet (DirPosition))
        {
            Root.close ();
            break;
        }

        while ((Work_t::None == Response) && Entry.openNext (&Root, O_READ))
        {
            FeedWDT ();
            DirPosition = uint32_t (Root.curPosition ());
            if (!Entry.isDirectory () && !Entry.isHidden ())
            {
                memset (EntryName, 0x00, sizeof (EntryName));
                Entry.getName (EntryName, sizeof (EntryName) - 1);
                FileName = String (EntryName);
                String LowerName = FileName;
                LowerName.toLowerCase ();

                // only the working files of a sequence: another file with such an ending is not ours to touch
                if (LowerName.endsWith (String (CN_Dotfseq) + TempSuffix))
                {
                    Response = Work_t::RemoveLeftover;
                }
                else if (LowerName.endsWith (String (CN_Dotfseq) + DoneSuffix))
                {
                    // once per run: it may have had its turn already, ahead of the walk, with its sequence
                    if (!FileName.equalsIgnoreCase (FinishTriedName))
                    {
                        FinishTriedName = FileName;
                        Response        = Work_t::FinishRename;
                    }
                }
                else
                {
                    bool        WillRetry   = false;
                    int         FailureCode = FSEQ_DECODER_OK;
                    FileState_t State       = GetFileState (FileName, Entry, nullptr, &FailureCode, &WillRetry);
                    if ((FileState_t::WaitsForConversion == State) || WillRetry)
                    {
                        if (FileName.equalsIgnoreCase (ConvertTriedName))
                        {
                            // Run has tried this one already in this run, after finishing its leftover output
                        }
                        else if (ESP_SD.exists ((FileName + DoneSuffix).c_str ()))
                        {
                            // A complete output that is still there could not take the place of this file, or
                            // belongs to an older file of this name. Finishing that comes first, now, wherever
                            // the output is in the directory, unless the walk has been there and it failed. Run
                            // looks at this file again after a finish that worked.
                            if (!(FileName + DoneSuffix).equalsIgnoreCase (FinishTriedName))
                            {
                                FileName        = FileName + DoneSuffix;
                                FinishTriedName = FileName;
                                Response        = Work_t::FinishRename;
                            }
                        }
                        else
                        {
                            // the size fits: a larger file is not offered for conversion
                            InputBytes = uint32_t (Entry.fileSize ());
                            InputStamp = GetFileStamp (Entry);
                            Response   = Work_t::Convert;
                        }
                    }
                    else if (FileState_t::CannotConvert == State)
                    {
                        // passed over, at this start too: say why
                        ReportFailure (FileName, FailureCode, false);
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
void c_FseqConverter::RemoveLeftover (const String & FileName)
{
    // DEBUG_START;

    logcon (String (F ("Removing the interrupted conversion '")) + FileName + "'");
    RemoveWorkingFile (FileName, FileName.substring (0, FileName.length () - strlen (TempSuffix)));

    // DEBUG_END;
} // RemoveLeftover

//-----------------------------------------------------------------------------
/* Remove one of the working files of a sequence, or the sequence itself. True when the name is gone afterward.
   A reset inside a rename leaves one file under two of the three names (output, complete output, sequence).
   Removing one of them would free the data of the other, so a name that shares its data is left alone, whoever
   asks.
*/
bool c_FseqConverter::RemoveWorkingFile (const String & FileName, const String & FinalName)
{
    // DEBUG_START;

    bool   Response = false;
    bool   SameData = false;
    bool   Exists   = false;
    FsFile File;
    FsFile Other;

    ESP_SD.chdir ();
    if (File.open (FileName.c_str (), O_RDONLY))
    {
        Exists = true;
        if (0 != File.fileSize ())
        {
            const String Names[3] = {FinalName, FinalName + TempSuffix, FinalName + DoneSuffix};
            for (const String & OtherName : Names)
            {
                if (!SameData && !OtherName.equalsIgnoreCase (FileName) && Other.open (OtherName.c_str (), O_RDONLY))
                {
                    SameData = (0 != Other.fileSize ()) && (Other.firstSector () == File.firstSector ());
                    Other.close ();
                }
            }
        }
        File.close ();
    }

    if (SameData)
    {
        logcon (String (CN_stars) + "'" + FileName + F ("' is a second name for a file that is on the card under another name, and is left alone. Copy the sequence off the card and delete both names.") + CN_stars);
    }
    else if (!Exists)
    {
        Response = true;
    }
    else
    {
        Response = ESP_SD.remove (FileName.c_str ());
        if (!Response)
        {
            logcon (String (CN_stars) + F ("Could not remove '") + FileName + "'" + CN_stars);
        }
    }

    // DEBUG_END;
    return Response;
} // RemoveWorkingFile

//-----------------------------------------------------------------------------
bool c_FseqConverter::FinishRename (const String & DoneName)
{
    // DEBUG_START;

    String FinalName = DoneName.substring (0, DoneName.length () - strlen (DoneSuffix));
    logcon (String (F ("Finishing the conversion of '")) + FinalName + "'");
    InputBytes = 0;
    InputStamp = 0;
    int  Result   = ReplaceWithConverted (DoneName, FinalName, true);
    bool Response = (FSEQ_DECODER_OK == Result);
    if (!Response)
    {
        // on record only when there is a file under the final name to keep a record about
        ReportFailure (FinalName, Result, 0 != InputBytes);
    }

    // DEBUG_END;
    return Response;
} // FinishRename

//-----------------------------------------------------------------------------
/* Give a complete output its final name. Returns FSEQ_DECODER_OK when the final name holds an uncompressed
   sequence afterward (or, with CompareDates, a newer compressed one that waits for its own conversion), else the
   reason. InputBytes and InputStamp describe the file under the final name.
*/
int c_FseqConverter::ReplaceWithConverted (const String & DoneName, const String & FinalName, bool CompareDates)
{
    // DEBUG_START;

    int    Response      = FSEQ_DECODER_IO_ERROR;
    bool   TargetRemains = false;
    FsFile Target;
    FsFile Done;

    do // once
    {
        ESP_SD.chdir ();
        if (Target.open (FinalName.c_str (), O_RDONLY))
        {
            TargetRemains = true;
            InputBytes    = uint32_t (Target.fileSize ());
            InputStamp    = GetFileStamp (Target);
            FileState_t TargetState = GetFileState (FinalName, Target, nullptr, nullptr);
            bool        ReadOnly    = Target.isReadOnly ();
            bool        HaveDone    = Done.open (DoneName.c_str (), O_RDONLY);
            bool        SameData    = HaveDone && (0 != Done.fileSize ()) && (Done.firstSector () == Target.firstSector ());
            // an output carries the dates of the file it was made from
            bool        SameDates   = HaveDone && (GetFileStamp (Done) == InputStamp);
            Done.close ();
            Target.close ();

            if (SameData)
            {
                // A reset inside a rename leaves two names for one file. Removing either would free the data of the
                // other, so both stay; the final name is the one that plays.
                logcon (String (CN_stars) + "'" + DoneName + F ("' and '") + FinalName + F ("' are two names for one file and are left alone. Copy the sequence off the card and delete both names.") + CN_stars);
                TargetRemains = false;
                Response      = FSEQ_DECODER_OK;
                break;
            }

            if ((FileState_t::Ready == TargetState) || (FileState_t::Short == TargetState) || (CompareDates && !SameDates))
            {
                // another file took the name in the meantime (uncompressed, or compressed with other dates): it
                // is the newer one
                logcon (String (F ("Keeping '")) + FinalName + F ("' and removing the older conversion."));
                Response = FSEQ_DECODER_OK;
                RemoveWorkingFile (DoneName, FinalName);
                TargetRemains = false;
                break;
            }

            if (ReadOnly)
            {
                Response = FSEQ_CONVERT_READ_ONLY;
                break;
            }

            if (!RemoveWorkingFile (FinalName, FinalName))
            {
                // The compressed file may be half removed: power lost inside its removal shows the same way at
                // the next start. The complete output is then the only good copy, so it stays for the next start.
                TargetRemains = false;
                break;
            }
            TargetRemains = false;
        }

        // with the compressed file gone, a failure here leaves the complete output for the next start to rename
        if (!ESP_SD.rename (DoneName.c_str (), FinalName.c_str ()))
        {
            break;
        }

        Response = FSEQ_DECODER_OK;
    } while (false);

    if (TargetRemains)
    {
        // the compressed file stays, so the output has no use
        RemoveWorkingFile (DoneName, FinalName);
    }

    // DEBUG_END;
    return Response;
} // ReplaceWithConverted

//-----------------------------------------------------------------------------
bool c_FseqConverter::NeedsConversion (const String & FileName, FsFile & File, uint32_t * pOutputKB)
{
    bool        WillRetry = false;
    FileState_t State     = GetFileState (FileName, File, pOutputKB, nullptr, &WillRetry);
    return (FileState_t::WaitsForConversion == State) || WillRetry;
} // NeedsConversion

//-----------------------------------------------------------------------------
// The first 32 bytes say it all: "PSEQ", the version, the compression type in the low half of byte 20, and the
// figures the size of the frame data follows from.
c_FseqConverter::FileState_t c_FseqConverter::GetFileState (const String & FileName, FsFile & File, uint32_t * pOutputKB, int * pFailureCode, bool * pWillRetry)
{
    // DEBUG_START;

    FileState_t Response = FileState_t::NotASequence;
    uint8_t     Header[32];
    int         FailureCode = FSEQ_DECODER_OK;
    bool        WillRetry   = false;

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
        uint64_t IndexBytes      = 8 * ((uint64_t (Header[20] & 0xF0) << 4) | Header[21]);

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
            uint64_t OutputKB = (Channels * Frames) / 1024;
            *pOutputKB = (OutputKB > UINT32_MAX) ? UINT32_MAX : uint32_t (OutputKB);
        }

        Response = FileState_t::CannotConvert;
        if (CompressionType > 2)
        {
            // a compression this firmware does not know
            FailureCode = FSEQ_DECODER_NOT_FSEQ;
            break;
        }

        // The decoder counts in 32 bits. The output is the input header without its block index, then the frames.
        uint64_t ConvertedBytes = (Channels * Frames) + DataOffset - ((IndexBytes < DataOffset) ? IndexBytes : DataOffset);
        if ((File.fileSize () > UINT32_MAX) || (ConvertedBytes > UINT32_MAX))
        {
            FailureCode = FSEQ_DECODER_TOO_LARGE;
            break;
        }

        // the working files carry the name plus an ending
        if (FileName.length () + strlen (DoneSuffix) > MaxNameLength)
        {
            FailureCode = FSEQ_CONVERT_BAD_NAME;
            break;
        }

        // the converted file has to take the place of this one
        if (File.isReadOnly ())
        {
            FailureCode = FSEQ_CONVERT_READ_ONLY;
            break;
        }

        RecordLine_t Failure;
        if (FindFailure (FileName, uint32_t (File.fileSize ()), GetFileStamp (File), Failure))
        {
            FailureCode = Failure.Code;
            WillRetry   = WillTryAgain (Failure.Code, Failure.Count);
            break;
        }

        Response = FileState_t::WaitsForConversion;
    } while (false);

    if (nullptr != pFailureCode)
    {
        *pFailureCode = FailureCode;
    }
    if (nullptr != pWillRetry)
    {
        *pWillRetry = WillRetry;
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
        switch (FailureCode)
        {
            case FSEQ_DECODER_NO_ROOM:     { Response = "noroom";      break; }
            case FSEQ_DECODER_NO_MEMORY:   { Response = "memory";      break; }
            case FSEQ_DECODER_IO_ERROR:    { Response = "carderror";   break; }
            case FSEQ_DECODER_NOT_FSEQ:    { Response = "unsupported"; break; }
            case FSEQ_DECODER_TOO_LARGE:   { Response = "toolarge";    break; }
            case FSEQ_CONVERT_READ_ONLY:   { Response = "readonly";    break; }
            case FSEQ_CONVERT_BAD_NAME:    { Response = "name";        break; }
            case FSEQ_CONVERT_INTERRUPTED: { Response = "interrupted"; break; }
            default:                       { Response = "damaged";     break; }
        }
    }

    return Response;
} // GetFileStateName

//-----------------------------------------------------------------------------
// FindWork has set InputBytes and InputStamp from the directory entry.
bool c_FseqConverter::ConvertFile (const String & FileName)
{
    // DEBUG_START;

    bool               Response = false;
    int                Result   = FSEQ_DECODER_IO_ERROR;
    FseqDecoderStats_t Stats;
    uint32_t           StartTime = millis ();

    OutputName        = FileName + TempSuffix;
    OutputBytes       = 0;
    NextProgressBytes = 0;
    ProgressPercent   = 0;

    do // once
    {
        // Leave word of what is going on. Word that is still there at the next start means a reset got in the way.
        fs::File MarkerFile = LittleFS.open (ProgressMarker, "w");
        if (MarkerFile)
        {
            MarkerFile.print (FormatRecordLine (FileName, InputBytes, InputStamp, FSEQ_DECODER_OK, 0));
            MarkerFile.close ();
        }

        // An output left from an earlier start goes first. One that cannot go (see RemoveWorkingFile) ends this try.
        if (!RemoveWorkingFile (OutputName, FileName))
        {
            break;
        }

        ESP_SD.chdir ();
        if (!InputFile.open (FileName.c_str (), O_RDONLY))
        {
            // the card lists the file under a name it cannot open (characters outside its character set)
            Result = FSEQ_CONVERT_BAD_NAME;
            break;
        }
        logcon (String (F ("Converting the compressed sequence '")) + FileName + F ("' (") + String (InputBytes / 1024) + F (" KB)"));

        // With too little memory for the full history, a smaller one still works, only slower.
        FseqDecoderConfig_t Config = DecoderConfig;
        Result = FseqDecoderRun (*this, Config, Stats);
        while ((FSEQ_DECODER_NO_MEMORY == Result) && (Config.ringBytes > 512))
        {
            Config.ringBytes /= 2;
            Config.histSlots  = 1;
            Config.inSectors  = 1;
            if (OutputFile.isOpen ())
            {
                OutputFile.close ();
            }
            Result = FseqDecoderRun (*this, Config, Stats);
        }

        if (FSEQ_DECODER_OK == Result)
        {
            CopyFileTimes ();
        }
        if (OutputFile.isOpen ())
        {
            OutputFile.close ();
        }
        InputFile.close ();

        if (FSEQ_DECODER_OK != Result)
        {
            break;
        }

        // complete: mark it so, then let it take the place of the compressed file
        String DoneName = FileName + DoneSuffix;
        if (!RemoveWorkingFile (DoneName, FileName) || !ESP_SD.rename (OutputName.c_str (), DoneName.c_str ()))
        {
            Result = FSEQ_DECODER_IO_ERROR;
            break;
        }

        Result = ReplaceWithConverted (DoneName, FileName, false);
        if (FSEQ_DECODER_OK != Result)
        {
            break;
        }

        logcon (String ("'") + FileName + F ("' converted: ") + String (Stats.outBytes / 1024) + F (" KB in ") + String ((millis () - StartTime) / 1000) + F (" seconds"));
        Response = true;
    } while (false);

    if (!Response)
    {
        if (InputFile.isOpen ())
        {
            InputFile.close ();
        }
        if (OutputFile.isOpen ())
        {
            OutputFile.close ();
        }
        RemoveWorkingFile (OutputName, FileName);
        ReportFailure (FileName, Result, true);
    }

    // done with this file, one way or the other
    LittleFS.remove (ProgressMarker);

    // DEBUG_END;
    return Response;
} // ConvertFile

//-----------------------------------------------------------------------------
// Tell the user and, with Record, put the file on record. InputBytes and InputStamp describe the file.
void c_FseqConverter::ReportFailure (const String & FileName, int Code, bool Record)
{
    // DEBUG_START;

    String Reason;
    switch (Code)
    {
        case FSEQ_DECODER_NO_ROOM:
        {
            Reason = String (F ("the SD card does not have ")) + String (OutputBytes / 1024) + F (" KB of free space in one piece");
            break;
        }
        case FSEQ_DECODER_NO_MEMORY:
        {
            Reason = F ("not enough memory");
            break;
        }
        case FSEQ_DECODER_IO_ERROR:
        {
            Reason = F ("the SD card reported an error");
            break;
        }
        case FSEQ_DECODER_NOT_FSEQ:
        {
            Reason = F ("not a compressed sequence this firmware knows");
            break;
        }
        case FSEQ_DECODER_TOO_LARGE:
        {
            Reason = F ("the sequence is larger than 4 GB");
            break;
        }
        case FSEQ_CONVERT_READ_ONLY:
        {
            Reason = F ("the file is read only");
            break;
        }
        case FSEQ_CONVERT_BAD_NAME:
        {
            Reason = F ("the SD card cannot open a file of this name");
            break;
        }
        case FSEQ_CONVERT_INTERRUPTED:
        {
            Reason = F ("the device was reset during its conversion");
            break;
        }
        default:
        {
            Reason = String (F ("the file is damaged (check ")) + String (Code) + ")";
            break;
        }
    }
    logcon (String (CN_stars) + F ("Cannot convert '") + FileName + F ("': ") + Reason + CN_stars);

    // a read only file says so itself, at every look
    if (Record && (FSEQ_CONVERT_READ_ONLY != Code))
    {
        AddFailure (FileName, InputBytes, InputStamp, Code);
    }

    // DEBUG_END;
} // ReportFailure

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
    // ConvertFile has removed an output left from an earlier start: what is truncated here can only be our own
    ESP_SD.chdir ();
    if (OutputFile.open (OutputName.c_str (), O_RDWR | O_CREAT | O_TRUNC))
    {
        // One piece of the final size: tells now whether the card has the room, and lets the history be read back
        // without walking the cluster chain. A card with the room only in pieces is turned down.
        // On a large card that is nearly full the search for a free run reads the allocation table for seconds
        // without a pause, longer than the software watchdog of the ESP8266 allows.
#ifdef ARDUINO_ARCH_ESP8266
        ESP.wdtDisable ();
#endif // def ARDUINO_ARCH_ESP8266
        Response = OutputFile.preAllocate (TotalBytes);
#ifdef ARDUINO_ARCH_ESP8266
        ESP.wdtEnable (uint32_t (0));
#endif // def ARDUINO_ARCH_ESP8266
    }
    FeedWDT ();

    // DEBUG_END;
    return Response;
} // BeginOutput

//-----------------------------------------------------------------------------
bool c_FseqConverter::WriteOutput (uint32_t Position, const uint8_t * Data, uint32_t Size)
{
    bool     Response     = true;
    uint32_t ProgressStep = OutputBytes / 10;

    if (OutputFile.curPosition () != Position)
    {
        Response = OutputFile.seekSet (Position);
    }
    Response = Response && (Size == OutputFile.write (Data, Size));
    KeepWatchdogFed ();

    // a file of a few bytes has no steps to report
    if (Response && (0 != ProgressStep) && (Position + Size >= NextProgressBytes) && (ProgressPercent < 90))
    {
        ProgressPercent   += 10;
        NextProgressBytes += ProgressStep;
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
