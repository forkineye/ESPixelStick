/*
* FileMgr.cpp - Output Management class
*
* Project: ESPixelStick - An ESP8266 / ESP32 and E1.31 based pixel driver
* Copyright (c) 2021, 2025 Shelby Merrick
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
#include <Int64String.h>
#include <TimeLib.h>

#include "FileMgr.hpp"
#include "network/NetworkMgr.hpp"
#include "output/OutputMgr.hpp"
#include "input/InputMgr.hpp"
#include "UnzipFiles.hpp"
#include "FseqConverter.hpp"
#include "service/FPPDiscovery.h"
#include "WebMgr.hpp"

SdFs sd;
const int8_t DISABLE_CS_PIN = -1;

#if HAS_SDIO_CLASS
#define SD_CONFIG SdioConfig(FIFO_SDIO)
#elif ENABLE_DEDICATED_SPI
#define SD_CONFIG SdSpiConfig(SD_CS_PIN, DEDICATED_SPI, SD_SCK_MHZ(16))
#else  // HAS_SDIO_CLASS
#define SD_CONFIG SdSpiConfig(SD_CS_PIN, SHARED_SPI, SD_SCK_MHZ(16))
#endif  // HAS_SDIO_CLASS

#ifdef SIMULATE_SD
char XlateFileMode[3] = { CN_r[0], CN_w[0], CN_w[0] };
#else
oflag_t XlateFileMode[3] = { O_READ , O_WRITE | O_CREAT, O_WRITE | O_APPEND };
#endif // def SIMULATE_SD

// An upload is written under its final name plus this suffix and renamed when it is complete, so the previous
// copy stays in place until then and a transfer that breaks off leaves nothing under the real name.
static const char UploadTempSuffix[] = ".upload";
// How often the directory entry of a file being uploaded is brought up to date on the card.
static const uint32_t UploadSyncIntervalBytes = 64 * 1024;
// An upload buffers its data in the end of the output buffer that no configured output uses, so the show keeps
// running while the file arrives. With fewer whole sectors than this back there, the upload takes the whole
// output buffer instead and the outputs pause, as they always did.
#ifndef UPLOAD_KEEP_PLAYING_MIN_BYTES
#   define UPLOAD_KEEP_PLAYING_MIN_BYTES (2 * SD_BLOCK_SIZE)
#endif // ndef UPLOAD_KEEP_PLAYING_MIN_BYTES
#ifndef UPLOAD_TAIL_MAX_BYTES
#   define UPLOAD_TAIL_MAX_BYTES MAX_SD_BUFFER_SIZE
#endif // ndef UPLOAD_TAIL_MAX_BYTES
// The segments of an upload sit in the heap until the receive callback has consumed them, and more of them
// queue up while the player uses the time between them: inside the callback the free heap runs up to about
// 5 KB below what it was when the upload started. With less than this free at the start, the show stops for
// the upload as it always did, so that the heap stays above the floors the rest of the firmware counts on.
#ifndef UPLOAD_KEEP_PLAYING_MIN_HEAP
#   define UPLOAD_KEEP_PLAYING_MIN_HEAP (9 * 1024)
#endif // ndef UPLOAD_KEEP_PLAYING_MIN_HEAP
static const uint32_t UploadKeepPlayingMinBytes = UPLOAD_KEEP_PLAYING_MIN_BYTES;
static const uint32_t UploadKeepPlayingMinHeap  = UPLOAD_KEEP_PLAYING_MIN_HEAP;

#ifdef SUPPORT_FTP
#include <SimpleFTPServer.h>
FtpServer   ftpSrv;

//-----------------------------------------------------------------------------
static const uint32_t FileConvertQuietMs = 45000;      ///< how long nothing may be uploading or playing before the reboot that converts waiting files
static const uint32_t FileConvertFtpIdleMs = 600000;   ///< an FTP session without a sign of life for this long no longer holds the reboot off
static const uint32_t FileConvertRebootLoops = 10000;  ///< loop() passes between the reboot request and the reboot, so that a DelayReboot() of somebody else can still hold it off
static const uint32_t FseqListRebuildDelayMs = 1000;   ///< how long Poll() waits after an FTP change before rebuilding the list

void ftp_callback(FtpOperation ftpOperation, uint32_t freeSpace, uint32_t totalSpace)
{
    FeedWDT();
    switch (ftpOperation)
    {
        case FTP_CONNECT:
        {
            FileMgr.SetFtpSessionOpen(true);
            InputMgr.SetOperationalState(false);
            LOG_PORT.println(F("FTP: Connected!"));
            break;
        }

        case FTP_DISCONNECT:
        {
            // The library reports uploads and deletes, not renames: look at the card once more. Only after a real
            // session: the library also reports a disconnect whenever the server is stopped.
            if (FileMgr.IsFtpSessionOpen ())
            {
                FileMgr.RequestFseqListRebuild ();
            }
            // A rebuild requested by this session runs now, while the inputs are still paused for the
            // session and the data connection is gone, rather than a second later with the show running.
            FileMgr.ServePendingFseqListRebuild (true);
            FileMgr.SetFtpSessionOpen(false);
            InputMgr.SetOperationalState(true);
            LOG_PORT.println(F("FTP: Disconnected!"));
            break;
        }

        case FTP_FREE_SPACE_CHANGE:
        {
            // Not here: this runs inside the library's transfer handling while the data connection
            // and its buffers are still alive, and the rebuild's file open then runs out of heap on
            // an ESP8266. Poll() does it a second from now, when the transfer has been torn down.
            FileMgr.RequestFseqListRebuild();
            LOG_PORT.println (F ("FTP: Free space change. Rebuilding FSEQ file list"));
            break;
        }

        default:
        {
            LOG_PORT.println(F("FTP: unknown callback!"));
            break;
        }
    }
};

//-----------------------------------------------------------------------------
void ftp_transferCallback(FtpTransferOperation ftpOperation, const char* name, uint32_t transferredSize)
{
    FeedWDT();
    FileMgr.NoteFtpActivity();
    switch (ftpOperation)
    {
        case FTP_UPLOAD_START:
        {
            LOG_PORT.println(String(F("FTP: Start Uploading '")) + name + "'");
#ifdef SUPPORT_FSEQ_CONVERT
            // a new file under this name: what the converter has on record about the old one is void
            c_FseqConverter::ForgetFile(String(name));
#endif // def SUPPORT_FSEQ_CONVERT
            // size_t free = heap_caps_get_largest_free_block(0x1800);
            // LOG_PORT.printf("heap: 0x%x\n", free);
            break;
        }

        case FTP_UPLOAD:
        {
            // LOG_PORT.printf("FTP: Upload of file %s byte %u\n", name, transferredSize);
            // size_t free = heap_caps_get_largest_free_block(0x1800);
            // LOG_PORT.printf("heap: 0x%x\n", free);
            break;
        }

        case FTP_TRANSFER_STOP:
        {
            LOG_PORT.println(String(F("FTP: Done Uploading '")) + name + "'");
            // size_t free = heap_caps_get_largest_free_block(0x1800);
            // LOG_PORT.printf("heap: 0x%x\n", free);
            break;
        }

        case FTP_TRANSFER_ERROR:
        {
            LOG_PORT.println(String(F("FTP: Error Uploading '")) + name + "'");
            break;
        }

        default:
        {
            LOG_PORT.println(F("FTP: Unknown Transfer Callback!"));
            break;
        }
    }

  /* FTP_UPLOAD_START = 0,
   * FTP_UPLOAD = 1,
   *
   * FTP_DOWNLOAD_START = 2,
   * FTP_DOWNLOAD = 3,
   *
   * FTP_TRANSFER_STOP = 4,
   * FTP_DOWNLOAD_STOP = 4,
   * FTP_UPLOAD_STOP = 4,
   *
   * FTP_TRANSFER_ERROR = 5,
   * FTP_DOWNLOAD_ERROR = 5,
   * FTP_UPLOAD_ERROR = 5
   */
};
#endif // def SUPPORT_FTP

//-----------------------------------------------------------------------------
///< Start up the driver and put it into a safe mode
c_FileMgr::c_FileMgr ()
{
#ifdef ARDUINO_ARCH_ESP32
    SdAccessSemaphore = xSemaphoreCreateBinary();
    UnLockSd();
#endif // def ARDUINO_ARCH_ESP32
    fsUploadFileName.reserve(256);
    InitSdFileList ();
} // c_FileMgr

//-----------------------------------------------------------------------------
///< deallocate any resources and put the output channels into a safe state
c_FileMgr::~c_FileMgr ()
{
    // DEBUG_START;

    // DEBUG_END;

} // ~c_FileMgr

//-----------------------------------------------------------------------------
///< Start the module
#ifdef SUPPORT_BOOT_TRACE
//-----------------------------------------------------------------------------
// Debug aid: append one line to /boottrace.txt. Begin() keeps the previous boot's file as
// /boottrace.prev. Read them with GET /conf/boottrace.txt and GET /conf/boottrace.prev.
//
// LittleFS.open() allocates the file object and its cache with a plain new, which is fatal on the
// ESP8266 when it fails, and a trace line is wanted most when the heap is at its worst. A line is
// only written while a block of BootTraceHeapReserve bytes is free; what was skipped is counted
// and reported with the next line that gets through.
static const uint32_t BootTraceHeapReserve  = 1024;
static uint32_t       BootTraceLinesSkipped = 0;

bool c_FileMgr::BootTraceCanWrite ()
{
#ifdef ARDUINO_ARCH_ESP8266
    return ESP.getMaxFreeBlockSize () >= BootTraceHeapReserve;
#else
    return ESP.getMaxAllocHeap () >= BootTraceHeapReserve;
#endif // def ARDUINO_ARCH_ESP8266
} // BootTraceCanWrite

void c_FileMgr::BootTrace (const char * Stage)
{
    if (!BootTraceCanWrite ())
    {
        BootTraceLinesSkipped++;
        return;
    }

    fs::File TraceFile = LittleFS.open ("/boottrace.txt", "a");
    if (TraceFile)
    {
        if (TraceFile.size () < 6000)
        {
            if (BootTraceLinesSkipped)
            {
                TraceFile.print (millis ());
                TraceFile.print (F (" ms heap "));
                TraceFile.print (ESP.getFreeHeap ());
                TraceFile.print (F (" trace lines skipped while the heap was short: "));
                TraceFile.println (BootTraceLinesSkipped);
                BootTraceLinesSkipped = 0;
            }
            TraceFile.print (millis ());
            TraceFile.print (F (" ms heap "));
            TraceFile.print (ESP.getFreeHeap ());
            TraceFile.print (' ');
            TraceFile.println (Stage);
        }
        TraceFile.close ();
    }
} // BootTrace
#endif // def SUPPORT_BOOT_TRACE

void c_FileMgr::Begin ()
{
    // DEBUG_START;

    do // once
    {
        if (!LittleFS.begin ())
        {
            String msg = String(CN_stars) + F (" Flash file system did not initialize correctly ") + CN_stars;
            RequestReboot(msg, 1000, true);
            break;
        }

        #ifdef ARDUINO_ARCH_ESP32
        logcon (String (F ("Flash file system initialized. Used = ")) + String (LittleFS.usedBytes ()) + String (F (" out of ")) + String (LittleFS.totalBytes()) );
        #else
        logcon (String (F ("Flash file system initialized.")));
        #endif // def ARDUINO_ARCH_ESP32

        listDir (LittleFS, String ("/"), 3);
#ifdef SUPPORT_BOOT_TRACE
        LittleFS.remove ("/boottrace.prev");
        LittleFS.rename ("/boottrace.txt", "/boottrace.prev");
#   ifdef ARDUINO_ARCH_ESP8266
        BootTrace ((String (F ("boot, reset reason: ")) + ESP.getResetReason () + F (" | ") + ESP.getResetInfo ()).c_str ());
#   else
        BootTrace ("boot");
#   endif // def ARDUINO_ARCH_ESP8266
#endif // def SUPPORT_BOOT_TRACE

        // StartSdCard();

    } while (false);

    // DEBUG_END;
} // begin

//-----------------------------------------------------------------------------
void c_FileMgr::StartSdCard ()
{
    // DEBUG_START;

    SetSpiIoPins ();
    #ifdef SUPPORT_UNZIP
    // DEBUG_V(String("FoundZipFile: ") + String(FoundZipFile))
    if(FoundZipFile)
    {
        // DEBUG_V("Start Unzipping");
        FeedWDT();
        UnzipFiles * Unzipper = new UnzipFiles();
        Unzipper->Run();
        delete Unzipper;
        String Reason = F("Requesting reboot after unzipping files");
        RequestReboot(Reason, 1, true);
    }
    #endif // def SUPPORT_UNZIP

    #ifdef SUPPORT_FSEQ_CONVERT
    // Sequences that arrived compressed are rewritten uncompressed once, here, while nothing else is running.
    if (SdCardInstalled)
    {
        FeedWDT();
        c_FseqConverter * Converter = new c_FseqConverter();
        Converter->Run();
        if (Converter->DidWork())
        {
            // the list was built before the conversion
            BuildFseqList(false);
        }
        delete Converter;
    }
    #endif // def SUPPORT_FSEQ_CONVERT

    // DEBUG_END;
} // StartSdCard

//-----------------------------------------------------------------------------
//    Cause the FTP operation to get re-established.
void c_FileMgr::UpdateFtp()
{
    // DEBUG_START;

    NetworkStateChanged(NetworkMgr.IsConnected());

    // DEBUG_END;
} // UpdateFtp

//-----------------------------------------------------------------------------
void c_FileMgr::NetworkStateChanged (bool NewState)
{
    // DEBUG_START;
#ifdef SUPPORT_FTP
    // DEBUG_V("Disable FTP");
    ftpSrv.end();

    // DEBUG_V(String("       NewState: ") + String(NewState));
    // DEBUG_V(String("SdCardInstalled: ") + String(SdCardInstalled));
    // DEBUG_V(String("     FtpEnabled: ") + String(FtpEnabled));
    if(NewState && SdCardInstalled && FtpEnabled)
    {
        logcon("Starting FTP server.");
        ftpSrv.setCallback(ftp_callback);
        ftpSrv.setTransferCallback(ftp_transferCallback);
        ftpSrv.begin(FtpUserName, FtpPassword, WelcomeString);
    }
    else
    {
        // DEBUG_V("Not starting FTP service");
    }
#endif // def SUPPORT_FTP

    // DEBUG_END;
} // NetworkStateChanged

//-----------------------------------------------------------------------------
void c_FileMgr::Poll()
 {
    // xDEBUG_START;
#ifdef SUPPORT_FTP
    if(FtpEnabled)
    {
        FeedWDT();
        ftpSrv.handleFTP();
    }
    else
    {
        // no server, no session
        FtpSessionOpen = false;
    }
#endif // def SUPPORT_FTP

    ServePendingFseqListRebuild (false);
    PollFileConversion ();
    // xDEBUG_END;
 } // Poll

//-----------------------------------------------------------------------------
/* True while something is going on that a reboot would cut off: an upload over HTTP or FTP, a list rebuild that is
   due, a show (played from the card in any mode, streamed, or an effect), a configuration that waits to be saved,
   or a firmware update.
*/
bool c_FileMgr::IsBusyForFileConversion ()
{
    // xDEBUG_START;

    bool Response = (INVALID_FILE_HANDLE != fsUploadFileHandle) || FseqListRebuildRequested;

    // a session that has shown no sign of life for a long time has lost its client
    Response |= FtpSessionOpen && !FtpSessionIdleTimer.IsExpired ();
    Response |= FPPDiscovery.PlayingAfile ();
    Response |= InputMgr.InputDataIsArriving ();
    Response |= ConfigSaveNeeded;
    Response |= WebMgr.FirmwareUpdateIsArriving ();

    // xDEBUG_END;
    return Response;
} // IsBusyForFileConversion

//-----------------------------------------------------------------------------
/* Compressed sequences and zip archives are processed when the card starts, so they need a reboot after they
   arrive. Nobody should have to remember it: once files are waiting and nothing has been uploading or playing
   for a while, take the reboot. A sequencer that sends one file after another keeps pushing the moment out.
*/
void c_FileMgr::PollFileConversion ()
{
    // xDEBUG_START;

    do // once
    {
        if (ConvertRebootRequested)
        {
            // On its way. Nothing is held here: with a reboot pending the inputs and outputs stand still, so
            // holding it would leave the device dark instead of letting something run.
            break;
        }

        bool Waiting = (0 != NumFilesToConvert);
#ifdef SUPPORT_UNZIP
        Waiting |= FoundZipFile;
#endif // def SUPPORT_UNZIP
        if (!Waiting || !ConvertRebootArmed || RebootInProgress ())
        {
            ConvertQuietCounting = false;
            break;
        }

        if (IsBusyForFileConversion () || !ConvertQuietCounting)
        {
            // busy, or the first look since the files arrived: the quiet time starts now
            ConvertQuietTimer.StartTimer (FileConvertQuietMs, false);
            ConvertQuietCounting = true;
            break;
        }

        if (!ConvertQuietTimer.IsExpired ())
        {
            break;
        }

        ConvertRebootArmed     = false;
        ConvertRebootRequested = true;
        String Reason = F ("Restarting to");
        if (0 != NumFilesToConvert)
        {
            Reason += String (F (" convert ")) + String (NumFilesToConvert) + F (" compressed sequence file(s)");
        }
#ifdef SUPPORT_UNZIP
        if (FoundZipFile)
        {
            Reason += String ((0 != NumFilesToConvert) ? F (" and") : F ("")) + F (" unpack the uploaded archive");
        }
#endif // def SUPPORT_UNZIP
        logcon (Reason);
        // Not at once: a configuration upload that starts in this very pass holds the reboot off with its own
        // DelayReboot(), and the configuration save at the end of loop() gets its turn.
        RequestReboot (Reason, FileConvertRebootLoops);
    } while (false);

    // xDEBUG_END;
} // PollFileConversion

//-----------------------------------------------------------------------------
void c_FileMgr::ServePendingFseqListRebuild (bool Now)
{
    // not while an HTTP upload is in flight: that path rebuilds the list itself when it is done
    if (FseqListRebuildRequested && (INVALID_FILE_HANDLE == fsUploadFileHandle) &&
        (Now || FseqListRebuildTimer.IsExpired ()))
    {
        FseqListRebuildRequested = false;
        BuildFseqList(false);
    }
} // ServePendingFseqListRebuild

//-----------------------------------------------------------------------------
void c_FileMgr::RequestFseqListRebuild ()
{
    FseqListRebuildTimer.StartTimer (FseqListRebuildDelayMs, false);
    FseqListRebuildRequested = true;
} // RequestFseqListRebuild

//-----------------------------------------------------------------------------
void c_FileMgr::NoteFtpActivity ()
{
    FtpSessionIdleTimer.StartTimer (FileConvertFtpIdleMs, false);
} // NoteFtpActivity

//-----------------------------------------------------------------------------
bool c_FileMgr::SetConfig (JsonObject & json)
{
    // DEBUG_START;

    bool ConfigChanged = false;
    bool SpiConfigChanged = false;
    JsonObject JsonDeviceConfig = json[(char*)CN_device].as<JsonObject>();
    if (JsonDeviceConfig)
    {
        // PrettyPrint (JsonDeviceConfig, "c_FileMgr");

        // DEBUG_V("miso_pin: " + String(miso_pin));
        // DEBUG_V("mosi_pin: " + String(mosi_pin));
        // DEBUG_V(" clk_pin: " + String(clk_pin));
        // DEBUG_V("  cs_pin: " + String(cs_pin));
        // DEBUG_V("   Speed: " + String(MaxSdSpeed));

        SpiConfigChanged |= setFromJSON (miso_pin,   JsonDeviceConfig, CN_miso_pin);
        SpiConfigChanged |= setFromJSON (mosi_pin,   JsonDeviceConfig, CN_mosi_pin);
        SpiConfigChanged |= setFromJSON (clk_pin,    JsonDeviceConfig, CN_clock_pin);
        SpiConfigChanged |= setFromJSON (cs_pin,     JsonDeviceConfig, CN_cs_pin);
        SpiConfigChanged |= setFromJSON (MaxSdSpeed, JsonDeviceConfig, CN_sdspeed);

        ConfigChanged |= setFromJSON (FtpUserName, JsonDeviceConfig, CN_user);
        ConfigChanged |= setFromJSON (FtpPassword, JsonDeviceConfig, CN_password);
        ConfigChanged |= setFromJSON (FtpEnabled,  JsonDeviceConfig, CN_enabled);

        #ifdef DEFAULT_SD_POWER_PIN
        ConfigChanged |= setFromJSON (sd_pwr_pin, JsonDeviceConfig, CN_sd_pwr_pin);
        ConfigChanged |= setFromJSON (sd_pwr_on,  JsonDeviceConfig, CN_sd_pwr_on);
        ConfigChanged |= setFromJSON (sd_pwr_dly, JsonDeviceConfig, CN_sd_pwr_dly);
        #endif // def DEFAULT_SD_POWER_PIN

        // DEBUG_V("miso_pin: " + String(miso_pin));
        // DEBUG_V("mosi_pin: " + String(mosi_pin));
        // DEBUG_V(" clk_pin: " + String(clk_pin));
        // DEBUG_V("  cs_pin: " + String(cs_pin));
        // DEBUG_V("   Speed: " + String(MaxSdSpeed));

        // DEBUG_V("ConfigChanged: " + String(ConfigChanged));
    }
    else
    {
        logcon (F ("No File Manager settings found."));
    }

    // DEBUG_V (String ("ConfigChanged: ") + String (ConfigChanged));
    // DEBUG_V (String ("SpiConfigChanged: ") + String (SpiConfigChanged));

    if(IsBooting)
    {
        // DEBUG_V("We are booting");
        StartSdCard ();
        SpiConfigChanged = false;
    }

    else if (SpiConfigChanged)
    {
        String msg = "SD Card gpio change requires reboot";
        RequestReboot(msg,1000);
    }

    if (ConfigChanged)
    {
        NetworkStateChanged(NetworkMgr.IsConnected());
    }

    // DEBUG_END;

    return ConfigChanged || SpiConfigChanged;

} // SetConfig

//-----------------------------------------------------------------------------
void c_FileMgr::GetConfig (JsonObject& json)
{
    // DEBUG_START;

    JsonWrite(json, CN_miso_pin,  miso_pin);
    JsonWrite(json, CN_mosi_pin,  mosi_pin);
    JsonWrite(json, CN_clock_pin, clk_pin);
    JsonWrite(json, CN_cs_pin,    cs_pin);
    JsonWrite(json, CN_sdspeed,   MaxSdSpeed);

    JsonWrite(json, CN_user,      FtpUserName);
    JsonWrite(json, CN_password,  FtpPassword);
    JsonWrite(json, CN_enabled,   FtpEnabled);

    #ifdef DEFAULT_SD_POWER_PIN
    JsonWrite(json, CN_sd_pwr_pin, sd_pwr_pin);
    JsonWrite(json, CN_sd_pwr_on,  sd_pwr_on);
    JsonWrite(json, CN_sd_pwr_dly, sd_pwr_dly);
    #endif // def DEFAULT_SD_POWER_PIN

    // DEBUG_END;

} // GetConfig

//-----------------------------------------------------------------------------
void c_FileMgr::GetStatus (JsonObject& json)
{
    // DEBUG_START;

#ifdef ARDUINO_ARCH_ESP32
    json[F ("size")] = LittleFS.totalBytes ();
    json[F ("used")] = LittleFS.usedBytes ();
#endif // def ARDUINO_ARCH_ESP32

    bool Waiting = (0 != NumFilesToConvert);
#ifdef SUPPORT_UNZIP
    Waiting |= FoundZipFile;
#endif // def SUPPORT_UNZIP
    if (Waiting)
    {
        // Sequences that wait for the reboot that processes them, or with a count of 0 an archive, their size on
        // the card, and the seconds until it is taken. -1: no reboot is planned, the files are processed at the next one. -2: one is planned
        // and held off for as long as the device is busy, which on a device that always shows something is forever.
        JsonObject jsonConvert = json[F ("fseqconvert")].to<JsonObject> ();
        int32_t    Seconds     = ConvertRebootRequested ? 0 : -1;
        if (ConvertRebootArmed && !ConvertRebootRequested)
        {
            if (IsBusyForFileConversion ())
            {
                Seconds = -2;
            }
            else if (ConvertQuietCounting)
            {
                Seconds = int32_t (ConvertQuietTimer.GetTimeRemaining () / 1000);
            }
        }
        JsonWrite (jsonConvert, F ("count"),   NumFilesToConvert);
        JsonWrite (jsonConvert, F ("kb"),      FilesToConvertKB);
        JsonWrite (jsonConvert, F ("seconds"), Seconds);
    }

    // DEBUG_END;

} // GetConfig

//------------------------------------------------------------------------------
// Call back for file timestamps.  Only called for file create and sync().
void dateTime(uint16_t* date, uint16_t* time, uint8_t* ms10)
{
    // LOG_PORT.println("DateTime Start");

    tmElements_t tm;
    breakTime(now(), tm);

    // LOG_PORT.println(String("time_t:") + String(now()));
    // LOG_PORT.println(String("Year Raw:") + String(tm.Year));
    // LOG_PORT.println(String("Year Adj:") + String(tm.Year + 1970));
    // LOG_PORT.println(String("Month:") + String(tm.Month));
    // LOG_PORT.println(String("Day:") + String(tm.Day));

    // Return date using FS_DATE macro to format fields.
    *date = FS_DATE(tm.Year+1970, tm.Month, tm.Day);
    // LOG_PORT.println(String("date:") + String(*date));

    // Return time using FS_TIME macro to format fields.
    *time = FS_TIME(tm.Hour, tm.Minute, tm.Second);
    // LOG_PORT.println(String("time:") + String(*time));

    // Return low time bits in units of 10 ms, 0 <= ms10 <= 199.
    *ms10 = 0;
    // LOG_PORT.println("DateTime End");
}

//-----------------------------------------------------------------------------
void c_FileMgr::SetSpiIoPins ()
{
    // DEBUG_START;

#if defined ARDUINO_ARCH_ESP8266
    ESP.wdtDisable();
#endif // def ARDUINO_ARCH_ESP8266

#if defined (SIMULATE_SD)
    if(!ESP_SDFS.exists(CN_slashsd))
    {
        ESP_SDFS.mkdir(CN_slashsd);
    }

    SdCardInstalled = true;
    SetSdSpeed();
    BuildFseqList(true);

#elif defined (SUPPORT_SD) || defined(SUPPORT_SD_MMC)
    if (SdCardInstalled)
    {
        // DEBUG_V("Terminate current SD session");
        ESP_SD.end ();
    }
    #ifdef DEFAULT_SD_POWER_PIN
    PowerCycleSdCard();
    #endif // def DEFAULT_SD_POWER_PIN

    FsDateTime::setCallback(dateTime);
    BOOT_TRACE ("sd start");
#ifdef ARDUINO_ARCH_ESP32
    // DEBUG_V();
    try
#endif // def ARDUINO_ARCH_ESP32
    {
#ifdef SIMULATE_SD
#elif defined (SUPPORT_SD_MMC)
        // DEBUG_V (String ("  Data 0: ") + String (SD_CARD_DATA_0));
        // DEBUG_V (String ("  Data 1: ") + String (SD_CARD_DATA_1));
        // DEBUG_V (String ("  Data 2: ") + String (SD_CARD_DATA_2));
        // DEBUG_V (String ("  Data 3: ") + String (SD_CARD_DATA_3));

        pinMode(SD_CARD_DATA_0, PULLUP);
        pinMode(SD_CARD_DATA_1, PULLUP);
        pinMode(SD_CARD_DATA_2, PULLUP);
        pinMode(SD_CARD_DATA_3, PULLUP);

        if(!ESP_SD.begin())
#else // ifndef SUPPORT_SD_MMC
#   ifdef ARDUINO_ARCH_ESP32
        // DEBUG_V (String ("miso_pin: ") + String (miso_pin));
        // DEBUG_V (String ("mosi_pin: ") + String (mosi_pin));
        // DEBUG_V (String (" clk_pin: ") + String (clk_pin));
        // DEBUG_V (String ("  cs_pin: ") + String (cs_pin));

        // DEBUG_V();
        SPI.end ();
        // DEBUG_V();
        pinMode(cs_pin, OUTPUT);
        // DEBUG_V();
#       ifdef USE_MISO_PULLUP
        // DEBUG_V("USE_MISO_PULLUP");
        // on some hardware MISO is missing a required pull-up resistor, use internal pull-up.
        ResetGpio(gpio_num_t(mosi_pin));
        pinMode(miso_pin, INPUT_PULLUP);
#       else
        // DEBUG_V();
        pinMode(miso_pin, INPUT);
        // DEBUG_V();
#       endif // def USE_MISO_PULLUP
        // DEBUG_V();
        SPI.begin (clk_pin, miso_pin, mosi_pin, cs_pin); // uses HSPI by default
#   else // ESP8266
        SPI.end ();
        SPI.begin ();
#   endif // ! ARDUINO_ARCH_ESP32
        // DEBUG_V();
        if (!ESP_SD.begin (SdSpiConfig(cs_pin, SHARED_SPI, SD_SCK_MHZ(16))))
#endif // !def SUPPORT_SD_MMC
        {
            // DEBUG_V();
            // logcon(String(F("No SD card installed")));
            SdCardInstalled = false;
            // DEBUG_V();
            if(nullptr == ESP_SD.card())
            {
                logcon(F("SD 'Card' setup failed."));
            }
            else if (ESP_SD.card()->errorCode())
            {
                logcon(String(F("SD Card Error: initialization failed - code: ")) + String(ESP_SD.card()->errorCode()));
                // DEBUG_V(String(F("SD Card initialization failed - data: ")) + String(ESP_SD.card()->errorData()));
                // printSdErrorText(&LOG_PORT, ESP_SD.card()->errorCode()); LOG_PORT.println("");
            }
            else if (ESP_SD.vol()->fatType() == 0)
            {
                logcon(F("SD Card Error: Can't find a valid FAT16/FAT32 partition."));
            }
            else
            {
                logcon(F("SD Card Error: Can't determine SD Card error type"));
            }
        }
        else
        {
            // DEBUG_V("SdCardInstalled = true");
            BOOT_TRACE ("sd ok");
            SdCardInstalled = true;
            // DEBUG_V();
            SetSdSpeed ();

            // DEBUG_V(String("SdCardSize: ") + int64String(SdCardSize));

            DescribeSdCardToUser ();
            // DEBUG_V();
        }

        // DEBUG_V();
#ifdef SUPPORT_BOOT_TRACE
        if (!SdCardInstalled) { BootTrace ("sd absent or failed"); }
        uint32_t ListStartTime = millis ();
#endif // def SUPPORT_BOOT_TRACE
        BuildFseqList(true);
#ifdef SUPPORT_BOOT_TRACE
        BootTrace ((String (F ("sd setup done, file list built in ")) + String (millis () - ListStartTime) + F (" ms")).c_str ());
#endif // def SUPPORT_BOOT_TRACE
        // DEBUG_V();
    }
#ifdef ARDUINO_ARCH_ESP32
    catch (const std::exception &e)
    {
        logcon (String (F ("ERROR: Could not init the SD Card: "))+ e.what());
        SdCardInstalled = false;
    }
#endif // def ARDUINO_ARCH_ESP32

    // SdFile::dateTimeCallback(dateTime);

#else // no sd defined
    SdCardInstalled = false;
#endif // defined (SUPPORT_SD) || defined(SUPPORT_SD_MMC)

#ifdef ARDUINO_ARCH_ESP8266
    ESP.wdtEnable(uint32_t(0));
#endif // def ARDUINO_ARCH_ESP8266
    // DEBUG_END;

} // SetSpiIoPins

//-----------------------------------------------------------------------------
void c_FileMgr::SetSdSpeed ()
{
    // DEBUG_START;
#ifdef SIMULATE_SD
    SdCardSize = ESP_SD.totalBytes();
#elif defined (SUPPORT_SD) || defined(SUPPORT_SD_MMC)
    if (SdCardInstalled)
    {
        // DEBUG_V();
        csd_t csd;
        uint8_t tran_speed = 0;

        CSD MyCsd;
        // DEBUG_V();
        ESP_SD.card()->readCSD(&csd);
        memcpy (&MyCsd, &csd.csd[0], sizeof(csd.csd));
        // DEBUG_V(String("TRAN Speed: 0x") + String(MyCsd.Decode_0.tran_speed,HEX));
        tran_speed = MyCsd.Decode_0.tran_speed;
        uint32_t FinalTranSpeedMHz = MaxSdSpeed;

        switch(tran_speed)
        {
            case 0x32:
            {
                FinalTranSpeedMHz = 25;
                break;
            }
            case 0x5A:
            {
                FinalTranSpeedMHz = 50;
                break;
            }
            case 0x0B:
            {
                FinalTranSpeedMHz = 100;
                break;
            }
            case 0x2B:
            {
                FinalTranSpeedMHz = 200;
                break;
            }
            default:
            {
                FinalTranSpeedMHz = 25;
            }
        }
        // DEBUG_V();
        FinalTranSpeedMHz = min(FinalTranSpeedMHz, MaxSdSpeed);
        SPI.setFrequency(FinalTranSpeedMHz * 1024 * 1024);
        logcon(String("Set SD speed to ") + String(FinalTranSpeedMHz) + "Mhz");

        SdCardSize =1024 *1024 * 0.000512 * csd.capacity();
        // DEBUG_V(String("SdCardSize: ") + int64String(SdCardSize));
    }
#endif // defined (SUPPORT_SD) || defined(SUPPORT_SD_MMC)

    // DEBUG_END;

} // SetSdSpeed

//-----------------------------------------------------------------------------
/*
    On occasion, the SD card is left in an unknown state that causes the SD card
    to appear to not be installed. A power cycle fixes the issue. Clocking the
    bus also causes any incomplete transaction to get cleared.
*/
void c_FileMgr::ResetSdCard()
{
    // DEBUG_START;
#ifndef SIMULATE_SD
    // send 0xff bytes until we get 0xff back
    byte ResetValue = 0x00;
    digitalWrite(cs_pin, LOW);
    SPI.beginTransaction(SPISettings());
    // DEBUG_V();
    uint32_t retry = 2000;
    while((0xff != ResetValue) && (--retry))
    {
        delay(1);
        ResetValue = SPI.transfer(0xff);
    }
    SPI.endTransaction();
    digitalWrite(cs_pin, HIGH);
#endif // ndef SIMULATE_SD

    // DEBUG_END;
} // ResetSdCard

//-----------------------------------------------------------------------------
void c_FileMgr::DeleteFlashFile (String FileName)
{
    // DEBUG_START;

    ConnrectFilename(FileName);

    if(LittleFS.exists(FileName)) { LittleFS.remove (FileName); }

    if(!FileName.equals(CN_fseqfilelist))
    {
        BuildFseqList(false);
    }

    // DEBUG_END;

} // DeleteConfigFile

//-----------------------------------------------------------------------------
void c_FileMgr::RenameFlashFile (String OldName, String NewName)
{
     // DEBUG_START;

    ConnrectFilename(OldName);
    ConnrectFilename(NewName);

     // DEBUG_V(String("OldName: ") + OldName);
     // DEBUG_V(String("NewName: ") + NewName);

    DeleteFlashFile(NewName);
    if(!LittleFS.rename(OldName, NewName))
    {
        logcon(String(CN_stars) + F("Could not rename '") + OldName + F("' to '") + NewName + F("'") + CN_stars);
    }

     // DEBUG_END;
} // RenameFlashFile

//-----------------------------------------------------------------------------
void c_FileMgr::listDir (fs::FS& fs, String dirname, uint8_t levels)
{
    // DEBUG_START;
    std::vector<String> ListOfSubDirectories;
    do // once
    {
        logcon (String (F ("Listing directory: ")) + dirname);

        File root = fs.open (dirname, CN_r);
        if (!root)
        {
            logcon (String (CN_stars) + F ("failed to open directory: ") + dirname + CN_stars);
            break;
        }

        if (!root.isDirectory ())
        {
            logcon (String (F ("Is not a directory: ")) + dirname);
            break;
        }

        File MyFile = root.openNextFile ();

        while (MyFile)
        {
            if (MyFile.isDirectory ())
            {
                ListOfSubDirectories.push_back(MyFile.name());
            }
            else
            {
                logcon ("'" + String (MyFile.name ()) + "': \t'" + String (MyFile.size ()) + "'");
            }
            MyFile = root.openNextFile ();
        }

        for(auto & CurrentSubDir : ListOfSubDirectories)
        {
            if (levels)
            {
                listDir (fs, dirname + "/" + CurrentSubDir, levels - 1);
            }
        }
    } while (false);

} // listDir

//-----------------------------------------------------------------------------
bool c_FileMgr::LoadFlashFile (const String& FileName, DeserializationHandler Handler)
{
    // DEBUG_START;

    bool retval = false;

    do // once
    {
        String CfgFileMessagePrefix = String (CN_Configuration_File_colon) + "'" + FileName + "' ";

        // DEBUG_V ("allocate the JSON Doc");
/*
        String RawFileData;
        if (false == ReadConfigFile (FileName, RawFileData))
        {
            logcon (String(CN_stars) + CfgFileMessagePrefix + F ("Could not read file.") + CN_stars);
            break;
        }
        logcon(RawFileData);
*/
        // DEBUG_V();
        fs::File file = LittleFS.open (FileName.c_str (), CN_r);
        // DEBUG_V();
        if (!file)
        {
            logcon (String (CN_stars) + CfgFileMessagePrefix + String (F (" Could not open file for reading ")) + CN_stars);
            break;
        }

        JsonDocument jsonDoc;
        jsonDoc.to<JsonObject>();

        // DEBUG_V ("Convert File to JSON document");
        DeserializationError error = deserializeJson (jsonDoc, file);
        file.close ();

        // DEBUG_V ("Error Check");
        if (error)
        {
            // logcon (CN_Heap_colon + String (ESP.getMaxFreeBlockSize ()));
            logcon (String(CN_stars) + CfgFileMessagePrefix + String (F ("Deserialzation Error. Error code = ")) + error.c_str () + CN_stars);
            // logcon (CN_plussigns + RawFileData + CN_minussigns);
	        // DEBUG_V (String ("                heap: ") + String (ESP.getFreeHeap ()));
    	    //  xDEBUG_V (String (" getMaxFreeBlockSize: ") + String (ESP.getMaxFreeBlockSize ()));
        	// xDEBUG_V (String ("           file.size: ") + String (file.size ()));
            break;
        }

        // DEBUG_V ();
        logcon (CfgFileMessagePrefix + String (F ("loaded.")));

        // DEBUG_V ();
        Handler (jsonDoc);

        // DEBUG_V();
        retval = true;

    } while (false);

    // DEBUG_END;
    return retval;

} // LoadFlashFile

//-----------------------------------------------------------------------------
bool c_FileMgr::SaveFlashFile (const String& FileName, String& FileData)
{
    // DEBUG_START;

    bool Response = SaveFlashFile (FileName, FileData.c_str ());

    // DEBUG_END;
    return Response;
} // SaveConfigFile

//-----------------------------------------------------------------------------
bool c_FileMgr::SaveFlashFile (const String& FileName, const char * FileData)
{
    // DEBUG_START;

    bool Response = false;
    String CfgFileMessagePrefix = String (CN_Configuration_File_colon) + "'" + FileName + "' ";
    // DEBUG_V (FileData);

    fs::File file = LittleFS.open (FileName.c_str (), CN_w);
    if (!file)
    {
        logcon (String (CN_stars) + CfgFileMessagePrefix + String (F ("Could not open file for writing..")) + CN_stars);
    }
    else
    {
        file.seek (0, SeekSet);
        file.print (FileData);
        file.close ();

        file = LittleFS.open (FileName.c_str (), CN_r);
        logcon (CfgFileMessagePrefix + String (F ("saved ")) + String (file.size ()) + F (" bytes."));
        file.close ();

        Response = true;
    }

    // DEBUG_END;
    return Response;
} // SaveConfigFile

//-----------------------------------------------------------------------------
bool c_FileMgr::SaveFlashFile(const String &FileName, JsonDocument &FileData)
{
    // DEBUG_START;
    bool Response = false;

    String CfgFileMessagePrefix = String(CN_Configuration_File_colon) + "'" + FileName + "' ";
    // DEBUG_V(String("CfgFileMessagePrefix: ") + CfgFileMessagePrefix);

    // serializeJson(FileData, LOG_PORT);
    // DEBUG_V("");

    // delay(100);
    // DEBUG_V("");

    // A document that ran out of memory while it was being built is incomplete.
    // Writing it would replace a good configuration file with a broken one, so keep the old file.
    if (FileData.overflowed() || FileData.isNull())
    {
        logcon(String(CN_stars) + CfgFileMessagePrefix + String(F("not saved: the document is incomplete due to an out of memory error.")) + CN_stars);
        return Response;
    }

    fs::File file = LittleFS.open(FileName.c_str(), CN_w);
    // DEBUG_V("");

    if (!file)
    {
        logcon(String(CN_stars) + CfgFileMessagePrefix + String(F("Could not open file for writing..")) + CN_stars);
    }
    else
    {
        // DEBUG_V("");
        file.seek(0, SeekSet);
        // DEBUG_V("");

        size_t NumBytesSaved = serializeJson(FileData, file);
        // DEBUG_V("");

        file.close();

        logcon(CfgFileMessagePrefix + String(F("saved ")) + String(NumBytesSaved) + F(" bytes."));

        Response = true;
    }

    // DEBUG_END;

    return Response;
} // SaveConfigFile

//-----------------------------------------------------------------------------
bool c_FileMgr::SaveFlashFile(const String & FileName, uint32_t index, uint8_t *data, uint32_t len, bool final)
{
    // DEBUG_START;
    bool Response = false;

    // a configuration file is arriving in pieces: the quiet time before a reboot to convert files starts over
    ConvertQuietCounting = false;

    String CfgFileMessagePrefix = String(CN_Configuration_File_colon) + "'" + FileName + "' ";
    // DEBUG_V(String("CfgFileMessagePrefix: ") + CfgFileMessagePrefix);
    // DEBUG_V(String("            FileName: ") + FileName);
    // DEBUG_V(String("               index: ") + String(index));
    // DEBUG_V(String("                 len: ") + String(len));
    // DEBUG_V(String("               final: ") + String(final));

    fs::File file;

    if(0 == index)
    {
        file = LittleFS.open(FileName.c_str(), CN_w);
    }
    else
    {
        file = LittleFS.open(FileName.c_str(), "a");
    }
    // DEBUG_V("");

    if (!file)
    {
        logcon(String(CN_stars) + CfgFileMessagePrefix + String(F("Could not open file for writing..")) + CN_stars);
    }
    else
    {
        // DEBUG_V("");
        file.seek(int(index), SeekMode::SeekSet);
        // DEBUG_V("");

        size_t NumBytesSaved = file.write(data, size_t(len));
        // DEBUG_V("");

        file.close();

        logcon(CfgFileMessagePrefix + String(F("saved ")) + String(NumBytesSaved) + F(" bytes."));

        Response = true;
    }

    // DEBUG_END;

    return Response;
} // SaveConfigFile

//-----------------------------------------------------------------------------
bool c_FileMgr::ReadFlashFile (const String& FileName, String& FileData)
{
    // DEBUG_START;

    bool GotFileData = false;
    String CfgFileMessagePrefix = String (CN_Configuration_File_colon) + "'" + FileName + "' ";

    // DEBUG_V (String("File '") + FileName + "' is being opened.");
    fs::File file = LittleFS.open (FileName.c_str (), CN_r);
    if (file)
    {
        // Suppress this for now, may add it back later
        //logcon (CfgFileMessagePrefix + String (F ("reading ")) + String (file.size()) + F (" bytes."));

        // DEBUG_V (String("File '") + FileName + "' is open.");
        file.seek (0, SeekSet);
        FileData = file.readString ();
        file.close ();
        GotFileData = true;

        // DEBUG_V (FileData);
    }
    else
    {
        logcon (String (CN_stars) + CN_Configuration_File_colon + "'" + FileName + F ("' not found.") + CN_stars);
    }

    // DEBUG_END;
    return GotFileData;
} // ReadConfigFile

//-----------------------------------------------------------------------------
bool c_FileMgr::ReadFlashFile (const String& FileName, JsonDocument & FileData)
{
    // DEBUG_START;
    bool GotFileData = false;

    do // once
    {
        String RawFileData;
        if (false == ReadFlashFile (FileName, RawFileData))
        {
            // DEBUG_V ("Failed to read file");
            break;
        }

        // did we actually get any data
        if (0 == RawFileData.length ())
        {
            // DEBUG_V ("File is empty");
            // nope, no data
            GotFileData = false;
            break;
        }

        // DEBUG_V ("Convert File to JSON document");
        DeserializationError error = deserializeJson (FileData, (const String)RawFileData);

        // DEBUG_V ("Error Check");
        if (error)
        {
            String CfgFileMessagePrefix = String (CN_Configuration_File_colon) + "'" + FileName + "' ";
            logcon (CN_Heap_colon + String (ESP.getFreeHeap ()));
            logcon (CfgFileMessagePrefix + String (F ("Deserialzation Error. Error code = ")) + error.c_str ());
            logcon (CN_plussigns + RawFileData + CN_minussigns);
            break;
        }

        // DEBUG_V ("Got config data");
        GotFileData = true;

    } while (false);

    // DEBUG_END;
    return GotFileData;

} // ReadConfigFile

//-----------------------------------------------------------------------------
bool c_FileMgr::ReadFlashFile (const String & FileName, byte * FileData, size_t maxlen)
{
    // DEBUG_START;
    bool GotFileData = false;

    do // once
    {
        // DEBUG_V (String("File '") + FileName + "' is being opened.");
        fs::File file = LittleFS.open (FileName.c_str (), CN_r);
        if (!file)
        {
            logcon (String (CN_stars) + CN_Configuration_File_colon + "'" + FileName + F ("' not found.") + CN_stars);
            break;
        }

        if (file.size() >= maxlen)
        {
            logcon (String (CN_stars) + CN_Configuration_File_colon + "'" + FileName + F ("' too large for buffer. ") + CN_stars);
            file.close ();
            break;
        }

        // Suppress this for now, may add it back later
        // Done at interrupt level. Cant use Strings
        // LOG_PORT.print   (FileName);
        // LOG_PORT.print   (" reading ");
        // LOG_PORT.print   (file.size ());
        // LOG_PORT.println (" bytes.");

        // DEBUG_V (String("File '") + FileName + "' is open.");
        file.seek (0, SeekSet);
        file.read (FileData, file.size());
        file.close ();

        GotFileData = true;

        // DEBUG_V (FileData);

    } while (false);

    // DEBUG_END;
    return GotFileData;

} // ReadConfigFile

//-----------------------------------------------------------------------------
bool c_FileMgr::FlashFileExists (const String & FileName)
{
    return LittleFS.exists (FileName.c_str ());

} // FlashFileExists

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void c_FileMgr::InitSdFileList ()
{
    // DEBUG_START;

    int index = 0;
    for (auto& currentFileListEntry : FileList)
    {
        currentFileListEntry.Filename.reserve(256);
        currentFileListEntry.handle  = INVALID_FILE_HANDLE;
        currentFileListEntry.entryId = index++;
    }

    // DEBUG_END;

} // InitFileList

//-----------------------------------------------------------------------------
int c_FileMgr::FileListFindSdFileHandle (FileId HandleToFind)
{
    // DEBUG_START;

    int response = -1;
    // DEBUG_V (String ("HandleToFind: ") + String (HandleToFind));

    if(INVALID_FILE_HANDLE != HandleToFind)
    {
        for (auto & currentFileListEntry : FileList)
        {
            // DEBUG_V (String ("currentFileListEntry.handle: ")  + String (currentFileListEntry.handle));
            // DEBUG_V (String ("currentFileListEntry.entryId: ") + String (currentFileListEntry.entryId));

            if (currentFileListEntry.handle == HandleToFind)
            {
                response = currentFileListEntry.entryId;
                break;
            }
        }
    }

    // DEBUG_END;

    return response;
} // FileListFindSdFileHandle

//-----------------------------------------------------------------------------
c_FileMgr::FileId c_FileMgr::CreateSdFileHandle ()
{
    // DEBUG_START;

    FileId response = INVALID_FILE_HANDLE;
    FileId FileHandle = millis ();

    // create a unique handle
    while (-1 != FileListFindSdFileHandle (FileHandle))
    {
        ++FileHandle;
    }

    // find an empty slot
    for (auto & currentFileListEntry : FileList)
    {
        if (currentFileListEntry.handle == INVALID_FILE_HANDLE)
        {
            currentFileListEntry.handle = FileHandle;
            response = FileHandle;
            // DEBUG_V(String("handle: ") + currentFileListEntry.handle);
            break;
        }
    }

    if (INVALID_FILE_HANDLE == response)
    {
        logcon (String (CN_stars) + F (" Could not allocate another file handle ") + CN_stars);
    }
    // DEBUG_V (String ("FileHandle: ") + String (FileHandle));

    // DEBUG_END;

    return response;
} // CreateFileHandle

//-----------------------------------------------------------------------------
void c_FileMgr::DeleteSdFile (const String & FileName)
{
    // DEBUG_START;
#ifdef SIMULATE_SD
    String NewFilename = String(CN_slashsdslash) + FileName;
    DeleteFlashFile(NewFilename);
    BuildFseqList(false);
#else
    LockSd();
    bool Removed = ESP_SD.remove (FileName);
    UnLockSd();
    // nothing deleted (the file was not there) means nothing to rebuild
    if (Removed)
    {
#ifdef SUPPORT_FSEQ_CONVERT
        c_FseqConverter::ForgetFile(FileName);
#endif // def SUPPORT_FSEQ_CONVERT
        BuildFseqList(false);
        // the leftover of an upload that failed made no room worth a reboot
        if (!FileName.endsWith (UploadTempSuffix))
        {
            NoteCardRoomChanged();
        }
    }
#endif // def SIMULATE_SD

    // DEBUG_END;

} // DeleteSdFile

//-----------------------------------------------------------------------------
void c_FileMgr::DescribeSdCardToUser ()
{
    // DEBUG_START;

    logcon (String (F ("SD Card Size: ")) + int64String (SdCardSize) + " Bytes");
/*
    // DEBUG_V("Open Root");
    FsFile root;
    ESP_SD.chdir();
    root.open("/", O_READ);
    printDirectory (root, 0);
    root.close();
    // DEBUG_V("Close Root");
*/
    // DEBUG_END;

} // DescribeSdCardToUser

//-----------------------------------------------------------------------------
void c_FileMgr::GetListOfSdFiles (std::vector<String> & Response)
{
    // DEBUG_START;

    char entryName[256];

    Response.clear();
    LockSd();
    do // once
    {
        if (false == SdCardIsInstalled ())
        {
            // DEBUG_V("No SD Card installed");
            break;
        }

#ifdef SIMULATE_SD

        File root = ESP_SD.open (CN_slashsd, CN_r);
        if (!root)
        {
            logcon (String (CN_stars) + F ("failed to open directory: ") + CN_slashsd + CN_stars);
            break;
        }

        if (!root.isDirectory ())
        {
            logcon (String (F ("Is not a directory: ")) + CN_slashsd);
            break;
        }

        File MyFile = root.openNextFile ();

        while (MyFile)
        {
            if(MyFile.isDirectory())
            {
                // not a file we are looking for
                continue;
            }

            String EntryName = String (MyFile.name());
            EntryName = EntryName.substring ((('/' == EntryName[0]) ? 1 : 0));
            // DEBUG_V ("EntryName: '" + EntryName + "'");
            // DEBUG_V ("EntryName.length(): " + String(EntryName.length ()));

            if ((!EntryName.isEmpty ()) &&
                (0 != MyFile.size ())
               )
            {
                // DEBUG_V ("Adding File: '" + EntryName + "'");
                Response.push_back(EntryName);
                logcon ("'" + EntryName + "': \t'" + String (MyFile.size ()) + "'");
            }

            MyFile = root.openNextFile ();
        }
#else
        FsFile Entry;
        FsFile dir;
        ESP_SD.chdir(); // Set to sd root
        if(!dir.open ("/", O_READ))
        {
            logcon("ERROR:GetListOfSdFiles: Could not open root dir");
            break;
        }

        while (Entry.openNext (&dir, O_READ))
        {
            if(!Entry.isFile() || Entry.isHidden())
            {
                // not a file we are looking for
                continue;
            }

            memset(entryName, 0x0, sizeof(entryName));
            Entry.getName(entryName, sizeof(entryName)-1);
            String EntryName = String (entryName);
            EntryName = EntryName.substring ((('/' == EntryName[0]) ? 1 : 0));
            // DEBUG_V ("EntryName: '" + EntryName + "'");
            // DEBUG_V ("EntryName.length(): " + String(EntryName.length ()));

            if ((!EntryName.isEmpty ()) &&
                (!EntryName.equals(String (F ("System Volume Information")))) &&
                (0 != Entry.size ())
               )
            {
                // DEBUG_V ("Adding File: '" + EntryName + "'");
                Response.push_back(EntryName);
            }

            Entry.close ();
        }

        dir.close();
#endif // ndef SUPPORT_SD
    } while (false);
    UnLockSd();

    // DEBUG_END;
} // GetListOfSdFiles

//-----------------------------------------------------------------------------
void c_FileMgr::printDirectory (FsFile & dir, int numTabs)
{
    // DEBUG_START;

    char entryName[256];
    FsFile Entry;
    String tabs = emptyString;
    tabs.reserve(2 * (numTabs + 1));
    for (uint8_t i = 0; i < numTabs; i++)
    {
        tabs = tabs + "  ";
    }

    while (Entry.openNext(&dir, O_READ))
    {
        FeedWDT();

        memset(entryName, 0x0, sizeof(entryName));
        Entry.getName(entryName, sizeof(entryName)-1);
        // DEBUG_V(String("entryName: '") + String(entryName) + "'");

        if (Entry.isDirectory ())
        {
            logcon (tabs + F ("> ") + entryName);
            printDirectory (dir, numTabs + 1);
            Entry.close();
            continue;
        }

        if(!Entry.isHidden())
        {
            // files have sizes, directories do not
            logcon (tabs + entryName + F (" - ") + int64String(Entry.size ()));
        }
        Entry.close();
    }

    // DEBUG_END;
} // printDirectory

//-----------------------------------------------------------------------------
void c_FileMgr::SaveSdFile (const String & FileName, String & FileData)
{
    // DEBUG_START;

    do // once
    {
        FileId FileHandle = INVALID_FILE_HANDLE;
        if (false == OpenSdFile (FileName, FileMode::FileWrite, FileHandle, -1))
        {
            logcon (String (F ("Could not open '")) + FileName + F ("' for writting."));
            break;
        }

        int WriteCount = WriteSdFile (FileHandle, (byte*)FileData.c_str (), (uint64_t)FileData.length ());
        logcon (String (F ("Wrote '")) + FileName + F ("' ") + String(WriteCount));

         // DEBUG_FILE_HANDLE (FileHandle);
        CloseSdFile (FileHandle);

    } while (false);

    // DEBUG_END;

} // SaveSdFile

//-----------------------------------------------------------------------------
void c_FileMgr::SaveSdFile (const String & FileName, JsonVariant & FileData)
{
    // DEBUG_START;
    String Temp;
    serializeJson (FileData, Temp);
    SaveSdFile (FileName, Temp);
    // DEBUG_END;
} // SaveSdFile

//-----------------------------------------------------------------------------
bool c_FileMgr::OpenSdFile (const String & _FileName, FileMode Mode, FileId & FileHandle, int FileListIndex)
{
    // DEBUG_START;
    // DEBUG_V(String("Mode: ") + String(Mode));

    bool FileIsOpen = false;
    #ifdef SIMULATE_SD
    String FileName = String(CN_slashsdslash) + _FileName;
    #else
    String FileName = _FileName;
    #endif
    do // once
    {
        if (!SdCardInstalled)
        {
            // no SD card is installed
            BOOT_TRACE ((String (F ("open: no card for ")) + FileName).c_str ());
            FileHandle = INVALID_FILE_HANDLE;
            break;
        }

        // DEBUG_V ();

        // DEBUG_V (String("FileName: '") + FileName + "'");

        if (FileMode::FileRead == Mode)
        {
            // DEBUG_V (String("Read mode"));
            // under the card lock: on the ESP32 an upload may be writing from another task right now
            LockSd();
            bool FileExists = ESP_SD.exists (FileName);
            UnLockSd();
            if (false == FileExists)
            {
                logcon (String (F ("ERROR: Cannot find '")) + FileName + F ("' for reading. File does not exist."));
                BOOT_TRACE ((String (F ("open: not found ")) + FileName).c_str ());
                break;
            }
        }
        // DEBUG_V ("File Exists");

        // do we have a pre defined index?
        if(-1 == FileListIndex)
        {
            // DEBUG_V("No predefined File Handle");
            FileHandle = CreateSdFileHandle ();
            // DEBUG_V (String("FileHandle: ") + String(FileHandle));

            FileListIndex = FileListFindSdFileHandle (FileHandle);
            // DEBUG_V(String("Using lookup File Index: ") + String(FileListIndex));
        }
        else
        {
            // DEBUG_V(String("Using predefined File Index: ") + String(FileListIndex));
            FileHandle = FileList[FileListIndex].handle;
        }

        // DEBUG_V("did we get an index");
        if (-1 != FileListIndex)
        {
            // DEBUG_V(String("Valid FileListIndex: ") + String(FileListIndex));
            FileList[FileListIndex].Filename = FileName;
            // DEBUG_V(String("Got file handle: ") + String(FileHandle));
            LockSd();
            #ifdef SIMULATE_SD
            FileList[FileListIndex].fsFile = ESP_SDFS.open (FileName, &XlateFileMode[Mode]);
            FileList[FileListIndex].IsOpen = true;
            #else
            FileList[FileListIndex].IsOpen = FileList[FileListIndex].fsFile.open(FileList[FileListIndex].Filename.c_str(), XlateFileMode[Mode]);
            #endif // def SIMULATE_SD
            UnLockSd();

            // DEBUG_V(String("ReadWrite: ") + String(XlateFileMode[Mode]));
            // xDEBUG_V(String("File Size: ") + String64(FileList[FileListIndex].fsFile.size()));
            FileList[FileListIndex].mode = Mode;

            // DEBUG_V("Open return");
            if (!FileList[FileListIndex].IsOpen)
            {
                logcon(String(F("ERROR: Could not open '")) + FileName + F("'."));
                BOOT_TRACE ((String (F ("open: failed ")) + FileName).c_str ());
                // release the file list entry
                 // DEBUG_FILE_HANDLE (FileHandle);
                FileList[FileListIndex].IsOpen = false;
                CloseSdFile(FileHandle);
                break;
            }
            // DEBUG_V("");

            LockSd();
            FileList[FileListIndex].size = FileList[FileListIndex].fsFile.size();
            UnLockSd();
            // DEBUG_V(String(FileList[FileListIndex].Filename) + " - " + String(FileList[FileListIndex].size));

            if (FileMode::FileWrite == Mode)
            {
                // DEBUG_V ("Write Mode");
                LockSd();
                FileList[FileListIndex].fsFile.seek (0);
                UnLockSd();
            }
            // DEBUG_V ();

            FileIsOpen = true;
            // DEBUG_V (String ("File.Handle: ") + String (FileList[FileListIndex].handle));
        }
        else
        {
            // DEBUG_V("Could not get a file list index");
        }

    } while (false);

    // DEBUG_END;
    return FileIsOpen;

} // OpenSdFile

//-----------------------------------------------------------------------------
bool c_FileMgr::ReadSdFile (const String & FileName, String & FileData)
{
    // DEBUG_START;

   bool GotFileData = false;
    FileId FileHandle = INVALID_FILE_HANDLE;

    // DEBUG_V (String("File '") + FileName + "' is being opened.");
    if (true == OpenSdFile (FileName, FileMode::FileRead, FileHandle, -1))
    {
        // DEBUG_V (String("File '") + FileName + "' is open.");
        int FileListIndex;
        if (-1 != (FileListIndex = FileListFindSdFileHandle (FileHandle)))
        {
            LockSd();
            FileList[FileListIndex].fsFile.seek (0);
            FileData = FileList[FileListIndex].fsFile.readString ();
            UnLockSd();
        }

         // DEBUG_FILE_HANDLE (FileHandle);
        CloseSdFile (FileHandle);
        GotFileData = (0 != FileData.length());

        // DEBUG_V (FileData);
    }
    else
    {
         // DEBUG_FILE_HANDLE (FileHandle);
        CloseSdFile (FileHandle);
        logcon (String (F ("SD file: '")) + FileName + String (F ("' not found.")));
    }

    // DEBUG_END;
    return GotFileData;

} // ReadSdFile

//-----------------------------------------------------------------------------
bool c_FileMgr::ReadSdFile (const String & FileName, JsonDocument & FileData)
{
    // DEBUG_START;

    bool GotFileData = false;
    FileId FileHandle = INVALID_FILE_HANDLE;

    // DEBUG_V (String("File '") + FileName + "' is being opened.");
    if (true == OpenSdFile (FileName, FileMode::FileRead, FileHandle, -1))
    {
        // DEBUG_V (String("File '") + FileName + "' is open.");
        int FileListIndex;
        if (-1 != (FileListIndex = FileListFindSdFileHandle (FileHandle)))
        {
            LockSd();
            FileList[FileListIndex].fsFile.seek (0);
            String RawFileData = FileList[FileListIndex].fsFile.readString ();
            UnLockSd();

            // DEBUG_V ("Convert File to JSON document");
            DeserializationError error = deserializeJson (FileData, RawFileData);

            // DEBUG_V ("Error Check");
            if (error)
            {
                String CfgFileMessagePrefix = String (CN_Configuration_File_colon) + "'" + FileName + "' ";
                logcon (CN_Heap_colon + String (ESP.getFreeHeap ()));
                logcon (CfgFileMessagePrefix + String (F ("Deserialzation Error. Error code = ")) + error.c_str ());
                logcon (CN_plussigns + RawFileData + CN_minussigns);
            }
            else
            {
                GotFileData = true;
            }
        }
         // DEBUG_FILE_HANDLE (FileHandle);
        CloseSdFile(FileHandle);
    }
    else
    {
        logcon (String (F ("SD file: '")) + FileName + String (F ("' not found.")));
    }

    // DEBUG_END;
    return GotFileData;

} // ReadSdFile

//-----------------------------------------------------------------------------
uint64_t c_FileMgr::ReadSdFile (const FileId& FileHandle, byte* FileData, uint64_t NumBytesToRead, uint64_t StartingPosition)
{
    // DEBUG_START;

    uint64_t response = 0;

    // DEBUG_V (String ("       FileHandle: ") + String (FileHandle));
    // DEBUG_V (String ("   NumBytesToRead: ") + String (NumBytesToRead));
    // DEBUG_V (String (" StartingPosition: ") + String (StartingPosition));

    int FileListIndex;
    if (-1 != (FileListIndex = FileListFindSdFileHandle (FileHandle)))
    {
        uint64_t BytesRemaining = uint64_t(FileList[FileListIndex].size - StartingPosition);
        uint64_t ActualBytesToRead = min(NumBytesToRead, BytesRemaining);
        // DEBUG_V(String("   BytesRemaining: ") + String(BytesRemaining));
        // DEBUG_V(String("ActualBytesToRead: ") + String(ActualBytesToRead));
        LockSd();
        FileList[FileListIndex].fsFile.seek(StartingPosition);
        // One block read through the file system. Stream::readBytes() would fetch the data one byte at a
        // time through timedRead(), which costs about 25 ms for a 555 channel frame on the ESP8266 and runs
        // inside the input manager's 25 ms ticker, where it starves the network stack and the main loop.
        int BytesRead = FileList[FileListIndex].fsFile.read(FileData, size_t(ActualBytesToRead));
        response = (BytesRead > 0) ? uint64_t(BytesRead) : 0;
        UnLockSd();
        // DEBUG_V(String("         response: ") + String64(response));
    }
    else
    {
        logcon (String (F ("ReadSdFile::ERROR::Invalid File Handle: ")) + String (FileHandle));
    }

    // DEBUG_END;
    return response;

} // ReadSdFile

//-----------------------------------------------------------------------------
void c_FileMgr::CloseSdFile (FileId& FileHandle)
{
    // DEBUG_START;
    // DEBUG_V(String("      FileHandle: ") + String(FileHandle));

    int FileListIndex;
    if (-1 != (FileListIndex = FileListFindSdFileHandle (FileHandle)))
    {
        // DEBUG_V("Close the file");
        LockSd();
        FileList[FileListIndex].fsFile.close ();
        UnLockSd();

        FileList[FileListIndex].IsOpen = false;
        FileList[FileListIndex].handle = INVALID_FILE_HANDLE;

        if (FileList[FileListIndex].IsOutputBufferTail)
        {
            // give the end of the output buffer back
            OutputMgr.ReleaseBufferTail ();
            FileList[FileListIndex].IsOutputBufferTail = false;
        }
        // the buffer is borrowed from the output buffer (all of it or its end), never owned
        FileList[FileListIndex].buffer.DataBuffer = nullptr;
        FileList[FileListIndex].buffer.size = 0;
        FileList[FileListIndex].buffer.offset = 0;
    }
    else
    {
        logcon (String (F ("CloseSdFile::ERROR::Invalid File Handle: ")) + String (FileHandle));
    }

    FileHandle = INVALID_FILE_HANDLE;

    // DEBUG_END;

} // CloseSdFile

//-----------------------------------------------------------------------------
uint64_t c_FileMgr::WriteSdFile (const FileId& FileHandle, byte* FileData, uint64_t NumBytesToWrite)
{
    // DEBUG_START;

    uint64_t NumBytesWritten = 0;
    do // once
    {
        int FileListIndex;
        // DEBUG_V (String("Bytes to write: ") + String(NumBytesToWrite));
        if (-1 == (FileListIndex = FileListFindSdFileHandle (FileHandle)))
        {
            // DEBUG_V (String("FileHandle: ") + String(FileHandle));
            logcon (String (F ("WriteSdFile::ERROR::Invalid File Handle: ")) + String (FileHandle));
            break;
        }

        // DEBUG_V (String("FileListIndex: ") + String(FileListIndex));
        SafeDelay(10);
        FeedWDT();
        LockSd();
        // DEBUG_V();
        NumBytesWritten = FileList[FileListIndex].fsFile.write((uint8_t*)FileData, NumBytesToWrite);
        // DEBUG_V();
        FileList[FileListIndex].fsFile.flush();
        // DEBUG_V();
        UnLockSd();
        FeedWDT();
        SafeDelay(10);
        // DEBUG_V (String (" FileHandle: ") + String (FileHandle));
        // DEBUG_V (String ("File.Handle: ") + String (FileList[FileListIndex].handle));

        if(NumBytesWritten != NumBytesToWrite)
        {
            logcon(String(F("ERROR: SD Write failed. Tried writting ")) + String(NumBytesToWrite) + F(" bytes. Actually wrote ") + String(NumBytesWritten) + F(" bytes."));
                    NumBytesWritten = 0;
                    break;
        }
    } while(false);

    // DEBUG_END;
    return NumBytesWritten;

} // WriteSdFile

//-----------------------------------------------------------------------------
/*
    Sequential write for large files (unzip): no delay and no flush per call.
    WriteSdFile() waits 2 x 10 ms and flushes after every call, which rewrites
    the directory entry and the allocation table each time. With a few KB per
    call that brought the unzip of a 2.7 MB sequence down to about 10 minutes.
    The data reaches the card when the file is closed (CloseSdFile).
*/
uint64_t c_FileMgr::WriteSdFileStream (const FileId& FileHandle, byte* FileData, uint64_t NumBytesToWrite)
{
    uint64_t NumBytesWritten = 0;
    do // once
    {
        int FileListIndex;
        if (-1 == (FileListIndex = FileListFindSdFileHandle (FileHandle)))
        {
            logcon (String (F ("WriteSdFileStream::ERROR::Invalid File Handle: ")) + String (FileHandle));
            break;
        }

        FeedWDT();
        LockSd();
        NumBytesWritten = FileList[FileListIndex].fsFile.write((uint8_t*)FileData, NumBytesToWrite);
        UnLockSd();
        FeedWDT();

        if(NumBytesWritten != NumBytesToWrite)
        {
            logcon(String(F("ERROR: SD Write failed. Tried writting ")) + String(NumBytesToWrite) + F(" bytes. Actually wrote ") + String(NumBytesWritten) + F(" bytes."));
            NumBytesWritten = 0;
            break;
        }
    } while(false);

    return NumBytesWritten;

} // WriteSdFileStream

//-----------------------------------------------------------------------------
/*
    Specialized function that buffers data until the buffer is
    full and then writes out the buffer as a single operation.
*/
uint64_t c_FileMgr::WriteSdFileBuf (const FileId& FileHandle, byte* FileData, uint64_t NumBytesInSourceBuffer)
{
    // DEBUG_START;

    uint64_t NumBytesWrittenToDestBuffer = 0;
    bool ForceWriteToSD = (0 == NumBytesInSourceBuffer);
    do // once
    {
        int FileListIndex;
        // DEBUG_V (String("    NumBytesInSourceBuffer: ") + String(NumBytesInSourceBuffer));
        // DEBUG_V (String("            ForceWriteToSD: ") + String(ForceWriteToSD));
        if (-1 == (FileListIndex = FileListFindSdFileHandle (FileHandle)))
        {
            logcon (String (F ("WriteSdFileBuf::ERROR::Invalid File Handle: ")) + String (FileHandle));
            break;
        }

        // are we using a buffer in front of the SD card?
        if(nullptr == FileList[FileListIndex].buffer.DataBuffer)
        {
            SafeDelay(10);
            FeedWDT();

            // DEBUG_V("Not using buffers");
            LockSd();
            NumBytesWrittenToDestBuffer = FileList[FileListIndex].fsFile.write(FileData, NumBytesInSourceBuffer);
            FileList[FileListIndex].fsFile.flush();
            UnLockSd();

            SafeDelay(20);
            FeedWDT();
        }
        else // buffered mode
        {
            // A keep-playing upload lives behind the configured channels. If the output configuration grew
            // under it, the next chunk would land on pixels and pixel data would overwrite file bytes: stop
            // here, at the first chunk, not at the next flush.
            if (FileList[FileListIndex].IsOutputBufferTail &&
                (OutputMgr.GetBufferTailSize () < FileList[FileListIndex].buffer.size))
            {
                logcon (F ("WriteSdFileBuf:ERROR:The output configuration changed during the upload"));
                NumBytesWrittenToDestBuffer = 0;
                break;
            }

            // Fill the buffer and write it only when it is full, so that every write to the card is one whole,
            // sector aligned buffer. A call with no data writes whatever is pending (the end of an upload).
            uint8_t * pSource   = FileData;
            uint64_t  BytesLeft = NumBytesInSourceBuffer;
            bool      Failed    = false;
            do
            {
                uint64_t SpaceRemaining = FileList[FileListIndex].buffer.size - FileList[FileListIndex].buffer.offset;
                uint64_t BytesToCopy    = min (SpaceRemaining, BytesLeft);
                if (BytesToCopy)
                {
                    memcpy (&(FileList[FileListIndex].buffer.DataBuffer[FileList[FileListIndex].buffer.offset]), pSource, BytesToCopy);
                    FileList[FileListIndex].buffer.offset += BytesToCopy;
                    pSource   += BytesToCopy;
                    BytesLeft -= BytesToCopy;
                    NumBytesWrittenToDestBuffer += BytesToCopy;
                }

                bool BufferIsFull = (FileList[FileListIndex].buffer.offset >= FileList[FileListIndex].buffer.size);
                if (!BufferIsFull && !ForceWriteToSD)
                {
                    break; // wait for more data
                }

                if (!FlushSdFileBuf (FileHandle))
                {
                    Failed = true;
                    break;
                }
            } while (BytesLeft);

            if (Failed)
            {
                NumBytesWrittenToDestBuffer = 0;
            }
        }
        // DEBUG_V (String (" FileHandle: ") + String (FileHandle));
        // DEBUG_V (String ("File.Handle: ") + String (FileList[FileListIndex].handle));

    } while(false);

    // DEBUG_END;
    return NumBytesWrittenToDestBuffer;

} // WriteSdFile

//-----------------------------------------------------------------------------
// Write whatever is pending in the file's buffer to the card. The directory entry is brought up to date every
// UploadSyncIntervalBytes rather than after every buffer; CloseSdFile() completes it.
bool c_FileMgr::FlushSdFileBuf (const FileId& FileHandle)
{
    // DEBUG_START;
    bool response = false;
    do // once
    {
        int FileListIndex;
        if (-1 == (FileListIndex = FileListFindSdFileHandle (FileHandle)))
        {
            logcon (String (F ("FlushSdFileBuf::ERROR::Invalid File Handle: ")) + String (FileHandle));
            break;
        }

        if (nullptr == FileList[FileListIndex].buffer.DataBuffer)
        {
            // nothing is buffered for this file
            response = true;
            break;
        }

        if (FileList[FileListIndex].IsOutputBufferTail &&
            (OutputMgr.GetBufferTailSize () < FileList[FileListIndex].buffer.size))
        {
            // the output configuration changed under the upload and the outputs now use this part of the buffer
            logcon (F ("FlushSdFileBuf:ERROR:The output configuration changed during the upload"));
            break;
        }

        uint64_t BytesToWrite = FileList[FileListIndex].buffer.offset;
        if (BytesToWrite)
        {
            FeedWDT();
            LockSd();
            uint64_t WroteToSdSize = FileList[FileListIndex].fsFile.write(FileList[FileListIndex].buffer.DataBuffer, BytesToWrite);
            UnLockSd();
            FeedWDT();
            FileList[FileListIndex].buffer.offset = 0;
            if (BytesToWrite != WroteToSdSize)
            {
                logcon (String("FlushSdFileBuf:ERROR:SD Write Failed. Tried to write: ") +
                        String(BytesToWrite) +
                        " bytes. Actually wrote: " + String(WroteToSdSize));
                break;
            }
            FileList[FileListIndex].buffer.BytesSinceSync += WroteToSdSize;
        }

        if (FileList[FileListIndex].buffer.BytesSinceSync >= UploadSyncIntervalBytes)
        {
            FileList[FileListIndex].buffer.BytesSinceSync = 0;
            LockSd();
            FileList[FileListIndex].fsFile.flush();
            UnLockSd();
        }
        response = true;
    } while (false);

    // DEBUG_END;
    return response;
} // FlushSdFileBuf

//-----------------------------------------------------------------------------
uint64_t c_FileMgr::WriteSdFile (const FileId& FileHandle, byte* FileData, uint64_t NumBytesToWrite, uint64_t StartingPosition)
{
    // DEBUG_START;
    uint64_t response = 0;
    int FileListIndex;
    if (-1 != (FileListIndex = FileListFindSdFileHandle (FileHandle)))
    {
        // DEBUG_V (String (" NumBytesToWrite: ") + String (NumBytesToWrite));
        // DEBUG_V (String ("StartingPosition: ") + String (StartingPosition));
        // DEBUG_V (String ("      FileHandle: ") + String (FileHandle));
        // DEBUG_V (String ("     File.Handle: ") + String (FileList[FileListIndex].handle));
        LockSd();
        FileList[FileListIndex].fsFile.seek (StartingPosition);
        UnLockSd();
        response = WriteSdFile (FileHandle, FileData, NumBytesToWrite, true);
    }
    else
    {
        logcon (String (F ("WriteSdFile::ERROR::Invalid File Handle: ")) + String (FileHandle));
    }

    // DEBUG_END;
    return response;

} // WriteSdFile

//-----------------------------------------------------------------------------
uint64_t c_FileMgr::GetSdFileSize (const String& FileName)
{
    // DEBUG_START;
    uint64_t response = 0;
    FileId Handle = INVALID_FILE_HANDLE;
    if(OpenSdFile (FileName, FileMode::FileRead, Handle, -1))
    {
        response = GetSdFileSize(Handle);
        // DEBUG_FILE_HANDLE (Handle);
        CloseSdFile(Handle);
    }
    else
    {
        logcon(String(F("Could not open '")) + FileName + F("' to check size."));
    }
    // DEBUG_END;
    return response;

} // GetSdFileSize

//-----------------------------------------------------------------------------
uint64_t c_FileMgr::GetSdFileSize (const FileId& FileHandle)
{
    // DEBUG_START;

    uint64_t response = 0;
    int FileListIndex;
    if (-1 != (FileListIndex = FileListFindSdFileHandle (FileHandle)))
    {
        LockSd();
        response = FileList[FileListIndex].fsFile.size ();
        UnLockSd();
    }
    else
    {
        logcon (String (F ("GetSdFileSize::ERROR::Invalid File Handle: ")) + String (FileHandle));
    }
    // DEBUG_V(String("response: ") + int64String(response));

    // DEBUG_END;
    return response;

} // GetSdFileSize

//-----------------------------------------------------------------------------
void c_FileMgr::RenameSdFile(const String & OldName, const String & NewName)
{
    // DEBUG_START;
    // DEBUG_V(String("OldName: '") + OldName + "'");
    // DEBUG_V(String("NewName: '") + NewName + "'");

#ifdef SIMULATE_SD
    RenameFlashFile(String(CN_slashsdslash) + OldName, String(CN_slashsdslash) + NewName);
#else
    LockSd();
    // only do this in the root dir
    ESP_SD.chdir();
    // rename does not work if the target already exists
    ESP_SD.remove(NewName);
    if(!ESP_SD.rename(OldName, NewName))
    {
        logcon(String(CN_stars) + F("Could not rename '") + OldName + F("' to '") + NewName + F("'") + CN_stars);
    }
#ifdef SUPPORT_FSEQ_CONVERT
    else
    {
        // a new file under this name (an upload that is complete)
        c_FseqConverter::ForgetFile(NewName);
    }
#endif // def SUPPORT_FSEQ_CONVERT
    UnLockSd();
#endif // ndef SIMULATE_SD
    // DEBUG_END;
} // RenameSdFile

//-----------------------------------------------------------------------------
/* Room may have been made on the card. Sequences that had none are worth another try, although they are the set the
   start left waiting: forget that set, so that this and every later list build arm the reboot.
*/
void c_FileMgr::NoteCardRoomChanged ()
{
    // DEBUG_START;

    if (!IsBooting && (0 != NumFilesWithoutRoom))
    {
        BootConvertSignature = ~ConvertSignature;
        ConvertRebootArmed   = true;
    }

    // DEBUG_END;
} // NoteCardRoomChanged

// true only while the list is built at the end of an upload that arrived complete
static bool ListBuildCompletesUpload = false;

//-----------------------------------------------------------------------------
// One file of the set that waits for a reboot. The sum over the set stands for the set, in any order.
static uint32_t WaitingFileSignature (const String & FileName, uint64_t FileSize)
{
    // FNV-1a
    uint32_t Response = 2166136261u;
    for (uint32_t index = 0; index < FileName.length (); index++)
    {
        Response = (Response ^ uint8_t (FileName[index])) * 16777619u;
    }
    return (Response ^ uint32_t (FileSize)) | 1;
} // WaitingFileSignature

//-----------------------------------------------------------------------------
void c_FileMgr::BuildFseqList(bool DisplayFileNames)
{
    // DEBUG_START;

    char entryName [256];
    do // once
    {
        if(!SdCardIsInstalled())
        {
            // no card, nothing waits
            NumFilesToConvert   = 0;
            FilesToConvertKB    = 0;
            NumFilesWithoutRoom = 0;
            ConvertSignature    = 0;
            FoundZipFile        = false;
            // DEBUG_V("No SD card installed.");
            BuildDefaultFseqList();
            break;
        }

        FeedWDT();

        uint32_t StartTime = millis();

        // The list is streamed to the flash file one entry at a time so the
        // memory needed does not grow with the number of files on the card.
        String TempFileName  = String(CN_fseqfilelist) + F(".tmp");
        String FinalFileName = String(CN_fseqfilelist) + F(".json");
        fs::File ListFile = LittleFS.open(TempFileName.c_str(), CN_w);
        if(!ListFile)
        {
            logcon(F("ERROR: Could not open the temporary FSEQ list file for writing."));
            break;
        }

        ListFile.print(F("{\"totalBytes\":"));
        ListFile.print(int64String(SdCardSize));
        ListFile.print(F(",\"files\":["));

        uint64_t usedBytes = 0;
        uint32_t numFiles = 0;

        LockSd();
        // What waits for a conversion is counted anew by every list build. Under the lock: on the ESP32 two
        // builds can be asked for at the same time, and their counts must not mix.
        NumFilesToConvert   = 0;
        FilesToConvertKB    = 0;
        NumFilesWithoutRoom = 0;
        ConvertSignature    = 0;
        FoundZipFile        = false;
    #ifdef SIMULATE_SD
        File InputDir = ESP_SD.open (CN_slashsd, CN_r);
    #else
        ESP_SD.chdir();
        FsFile InputDir = ESP_SD.open ("/", O_READ);
        ESP_SD.chdir();
    #endif // ndef SIMULATE_SD
        if(!InputDir)
        {
            UnLockSd();
            ListFile.close();
            LittleFS.remove(TempFileName.c_str());
            logcon(F("ERROR: Could not open SD card for Reading FSEQ List."));
            break;
        }

        // DEBUG_V(String("InputDir Name: ") + String(InputDir.name()));

    #ifdef SIMULATE_SD
        String CurrentEntryName = InputDir.getNextFileName();
        while (!CurrentEntryName.isEmpty())
        {
            // DEBUG_V("Process a file entry");
            // DEBUG_V(String("CurrentEntryName: ") + CurrentEntryName);

            FeedWDT();

            File CurrentEntry = ESP_SD.open(CurrentEntryName, CN_r);
            if(CurrentEntry.isDirectory())
            {
                // DEBUG_V("Skip embedded directory and hidden files");
                CurrentEntry.close();
                continue;
            }
/*
            AddFseqListEntry(ListFile, CurrentEntry, numFiles, usedBytes, DisplayFileNames);
*/
            CurrentEntry.close();
            CurrentEntryName = InputDir.getNextFileName ();

        } // end while
    #else
        FsFile CurrentEntry;
        while (CurrentEntry.openNext (&InputDir, O_READ))
        {
            // DEBUG_V("Process a file entry");
            FeedWDT();

            if(CurrentEntry.isDirectory() || CurrentEntry.isHidden())
            {
                // DEBUG_V("Skip embedded directory and hidden files");
                CurrentEntry.close();
                continue;
            }

            memset(entryName, 0x0, sizeof(entryName));
            CurrentEntry.getName (entryName, sizeof(entryName)-1);
            String EntryName = String (entryName);
            if (EntryName.endsWith (UploadTempSuffix))
            {
                // an upload that never completed, unless it is the one in progress
                CurrentEntry.close();
                if (!EntryName.equals (fsUploadTempName))
                {
                    logcon (String (F ("Removing incomplete upload '")) + EntryName + "'");
                    ESP_SD.remove (entryName);
                }
                continue;
            }
            AddFseqListEntry(ListFile, CurrentEntry, numFiles, usedBytes, DisplayFileNames);
            CurrentEntry.close();
        } // end while true

    #endif // ndef SIMULATE_SD

        InputDir.close();
        // taken under the lock: another list build may start over on the shared counters once it is released
        uint32_t BuiltSignature = ConvertSignature;
        UnLockSd();

        // close the array and add the descriptive data
        ListFile.print(F("],\"usedBytes\":"));
        ListFile.print(int64String(usedBytes));
        ListFile.print(F(",\"numFiles\":"));
        ListFile.print(numFiles);
        ListFile.print(F(",\"SdCardPresent\":true}"));
        ListFile.close();

        LittleFS.remove(FinalFileName.c_str());
        LittleFS.rename(TempFileName.c_str(), FinalFileName.c_str());

        logcon (String(F("FSEQ file list: ")) + String(numFiles) + F(" files in ") + String(millis() - StartTime) + F(" ms"));
        // What the start itself left waiting would only fail again, so a reboot is worth taking only for a set
        // of waiting files that differs from that one.
        if (IsBooting)
        {
            BootConvertSignature = BuiltSignature;
            ConvertRebootArmed   = false;
        }
        else if (BuiltSignature != BootConvertSignature)
        {
            // The set changed. It may change back (the waiting file deleted and uploaded again), which is a
            // change all the same: from here on, no set is the one the start left.
            BootConvertSignature = ~BuiltSignature;
            ConvertRebootArmed   = true;
        }
        else
        {
            ConvertRebootArmed = false;
        }
    } while(false);

    // String Temp;
    // ReadFlashFile(FSEQFILELIST, Temp);
    // DEBUG_V(Temp);

    // DEBUG_END;

} // BuildFseqList

//-----------------------------------------------------------------------------
// Append one file entry to the streamed FSEQ list. Returns true when an entry was written.
void c_FileMgr::AddFseqListEntry(fs::File & ListFile, FsFile & CurrentEntry, uint32_t & numFiles, uint64_t & usedBytes, bool DisplayFileNames)
{
	// DEBUG_START;

    char entryName [256];

	do // once
	{
        memset(entryName, 0x0, sizeof(entryName));
        CurrentEntry.getName (entryName, sizeof(entryName)-1);
        String EntryName = String (entryName);
        // DEBUG_V (         "EntryName: " + EntryName);
        // DEBUG_V ("EntryName.length(): " + String(EntryName.length ()));
        // DEBUG_V ("      entry.size(): " + int64String(CurrentEntry.size ()));

	    if (EntryName.isEmpty () || (0 == CurrentEntry.size()))
	    {
	        break;
	    }

	    FoundZipFile |= IsCompressed(EntryName);
        const char * FileStatus = nullptr;
#ifdef SUPPORT_UNZIP
        if (IsCompressed(EntryName))
        {
            ConvertSignature += WaitingFileSignature (EntryName, CurrentEntry.size ());
        }
#endif // def SUPPORT_UNZIP
#ifdef SUPPORT_FSEQ_CONVERT
        // what the file is to the player: the page marks the ones that are not ready
        int      FailureCode = FSEQ_DECODER_OK;
        bool     WillRetry   = false;
        c_FseqConverter::FileState_t FileState = c_FseqConverter::GetFileState (EntryName, CurrentEntry, nullptr, &FailureCode, &WillRetry);
        if ((c_FseqConverter::FileState_t::WaitsForConversion == FileState) || WillRetry)
        {
            // what the next start will work on
            ++NumFilesToConvert;
            FilesToConvertKB += uint32_t (CurrentEntry.size () / 1024);
            ConvertSignature += WaitingFileSignature (EntryName, CurrentEntry.size ());
            if (ListBuildCompletesUpload && EntryName.equals (fsUploadFileName))
            {
                // This list is built at the end of a complete upload of this very file. Under the name and size of
                // a file the start left waiting it would look like that file, which it is not: it is a change of
                // the set. An upload that failed changed nothing.
                ConvertSignature += 0x9E3779B9;
            }
            if (FSEQ_DECODER_NO_ROOM == FailureCode)
            {
                ++NumFilesWithoutRoom;
            }
        }
        FileStatus = c_FseqConverter::GetFileStateName (FileState, FailureCode);
#endif // def SUPPORT_FSEQ_CONVERT
        usedBytes += CurrentEntry.size ();

	    if(DisplayFileNames)
	    {
	        logcon (String(F("SD File: '")) + EntryName + "'   " + int64String(CurrentEntry.size()));
	    }

        uint16_t Date;
        uint16_t Time;
        CurrentEntry.getCreateDateTime (&Date, &Time);

        tmElements_t tm;
	    tm.Year   = FS_YEAR(Date) - 1970;
	    tm.Month  = FS_MONTH(Date);
	    tm.Day    = FS_DAY(Date);
	    tm.Hour   = FS_HOUR(Time);
	    tm.Minute = FS_MINUTE(Time);
	    tm.Second = FS_SECOND(Time);

	    JsonDocument EntryDoc;
	    JsonObject Entry = EntryDoc.to<JsonObject>();
	    Entry["name"]   = EntryName;
	    Entry["date"]   = makeTime(tm);
	    Entry["length"] = CurrentEntry.size ();
        if (nullptr != FileStatus)
        {
            Entry["status"] = FileStatus;
        }
	
	    if (numFiles)
	    {
	        ListFile.print(',');
	    }
	    serializeJson(EntryDoc, ListFile);
	    ++numFiles;

    } while(false);
	
	// DEBUG_END;
} // AddFseqListEntry

//-----------------------------------------------------------------------------
void c_FileMgr::FindFirstZipFile(String &FileName)
{
    // DEBUG_START;
    char entryName [256];

    do // once
    {
        if(!SdCardIsInstalled())
        {
            // DEBUG_V("No SD card installed.");
            break;
        }

        FeedWDT();
        LockSd();
#ifdef SIMULATE_SD
        File InputFile;
        InputFile = ESP_SD.open(CN_slashsd, CN_r);
        if(!InputFile)
#else
        FsFile InputFile;
        ESP_SD.chdir();
        if(!InputFile.open ("/", O_READ))
#endif // ndef SIMULATE_SD
        {
            UnLockSd();
            logcon(F("ERROR: Could not open SD card for Reading FSEQ List."));
            break;
        }

        // open output file, erase old data
        #ifdef SIMULATE_SD

        File CurrentEntry = InputFile.openNextFile();
        while (CurrentEntry)
        {
            // DEBUG_V("Process a file entry");
            FeedWDT();

            if(CurrentEntry.isDirectory())
            {
                // DEBUG_V("Skip embedded directory and hidden files");
                CurrentEntry.close();
                continue;
            }

            String EntryName = String (CurrentEntry.name());
            // DEBUG_V (         "EntryName: " + EntryName);
            // DEBUG_V ("EntryName.length(): " + String(EntryName.length ()));
            // DEBUG_V (String("      entry.size(): ") + int64String(CurrentEntry.size ()));

            // is this a zipped file?
            if(IsCompressed(EntryName))
            {
                FileName = EntryName;
                CurrentEntry.close();
                // InputFile.close();
                break;
            }
            else
            {
                // DEBUG_V("Skipping File");
            }
            CurrentEntry.close();
            CurrentEntry = InputFile.openNextFile();
        } // end while true
        #else
        ESP_SD.chdir();

        FsFile CurrentEntry;
        while (CurrentEntry.openNext (&InputFile, O_READ))
        {
            // DEBUG_V("Process a file entry");
            FeedWDT();

            if(CurrentEntry.isDirectory() || CurrentEntry.isHidden())
            {
                // DEBUG_V("Skip embedded directory and hidden files");
                CurrentEntry.close();
                continue;
            }

            memset(entryName, 0x0, sizeof(entryName));
            CurrentEntry.getName (entryName, sizeof(entryName)-1);
            String EntryName = String (entryName);
            // DEBUG_V (         "EntryName: " + EntryName);
            // DEBUG_V ("EntryName.length(): " + String(EntryName.length ()));
            // DEBUG_V ("      entry.size(): " + int64String(CurrentEntry.size ()));

            // is this a zipped file?
            if(IsCompressed(EntryName))
            {
                FileName = EntryName;
                CurrentEntry.close();
                InputFile.close();
                break;
            }
            else
            {
                // DEBUG_V("Skipping File");
            }
            CurrentEntry.close();
        } // end while true

        #endif // ndef SIMULATE_SD

        InputFile.close();
        UnLockSd();
    } while(false);

    // DEBUG_END;

} // FindFirstZipFile

//-----------------------------------------------------------------------------
bool c_FileMgr::handleFileUpload (
    const String & filename,
    size_t index,
    uint8_t* data,
    size_t len,
    bool final,
    uint32_t totalLen)
{
    // DEBUG_START;
    bool response = false;

    // try to keep a reboot from causing a corrupted file
    // DelayReboot(10000);

    // DEBUG_V (String ("filename: ") + filename);
    // DEBUG_V (String ("   index: ") + String (index));
    // DEBUG_V (String ("     len: ") + String (len));
    // DEBUG_V (String ("   final: ") + String (final));
    // DEBUG_V (String ("   total: ") + String (totalLen));

    do // once
    {
        FeedWDT();
        if ((0 == index))
        {
            // DEBUG_V("New File");
            handleFileUploadNewFile (filename, totalLen);
            expectedIndex = 0;
            // LOG_PORT.println(".");
        }

        if (index != expectedIndex)
        {
            if(fsUploadFileHandle != INVALID_FILE_HANDLE)
            {
                logcon (String(F("ERROR: Expected index: ")) + String(expectedIndex) + F(" does not match actual index: ") + String(index));

                // DEBUG_FILE_HANDLE (fsUploadFileHandle);
                // DEBUG_V(String("fsUploadFileName: ") + fsUploadFileName);
                AbortSdFileUpload ();
            }
            break;
        }

        // DEBUG_V (String ("fsUploadFileName: ") + String (fsUploadFileName));

        // update the next expected chunk id
        expectedIndex = index + len;
        size_t bytesWritten = 0;

        if (len)
        {
            // Write data
            // DEBUG_V ("UploadWrite: " + String (len) + String (" bytes"));
            bytesWritten = WriteSdFileBuf (fsUploadFileHandle, data, len);
            if ((millis () - fsUploadLastProgressMS) >= 5000)
            {
                fsUploadLastProgressMS = millis ();
#ifdef ARDUINO_ARCH_ESP32
                uint32_t FreeHeap = heap_caps_get_largest_free_block(0x1800);
#else
                uint32_t FreeHeap = ESP.getFreeHeap ();
#endif // def ARDUINO_ARCH_ESP32
                logcon (String (F ("Upload File: '")) + fsUploadFileName + F ("' ") + String (expectedIndex) + F (" of ") + String (totalLen) + F (" bytes, heap ") + String (FreeHeap));
            }
        }
        // PauseSdFile(fsUploadFile);

        if(len != bytesWritten)
        {
            // DEBUG_V("Write failed. Stop transfer");
            // DEBUG_FILE_HANDLE (fsUploadFileHandle);
            AbortSdFileUpload ();
            break;
        }
        response = true;
    } while(false);

    if ((true == final) && (fsUploadFileHandle != INVALID_FILE_HANDLE))
    {
        // write the remainder in the buffer, then complete the file
        bool Complete = FlushSdFileBuf (fsUploadFileHandle);
        uint32_t uploadTimeMS = (uint32_t)(millis() - fsUploadStartTime);
        FeedWDT();
        CloseSdFile (fsUploadFileHandle);

        if (Complete && totalLen && (expectedIndex != totalLen))
        {
            logcon (String (F ("Upload File: '")) + fsUploadFileName + F ("' ERROR: received ") + String (expectedIndex) + F (" of ") + String (totalLen) + F (" bytes"));
            Complete = false;
        }

        if (Complete)
        {
            // the previous copy under the real name goes away only now
            RenameSdFile (fsUploadTempName, fsUploadFileName);
            uint32_t RateKBps = (uploadTimeMS) ? uint32_t ((uint64_t (expectedIndex) * 1000) / (uint64_t (uploadTimeMS) * 1024)) : 0;
            logcon (String (F ("Upload File: '")) + fsUploadFileName +
                    F ("' Done (") + String (uploadTimeMS / 1000) + F ("s, ") + String (RateKBps) +
                    F (" KB/s). Received: ") + String(expectedIndex) +
                    F(" Bytes out of ") + String(totalLen) +
                    F(" bytes. FileLen: ") + GetSdFileSize(fsUploadFileName));
            FeedWDT();
            ListBuildCompletesUpload = true;
            BuildFseqList(false);
            ListBuildCompletesUpload = false;
        }
        else
        {
            DeleteSdFile (fsUploadTempName);
            response = false;
        }

        FeedWDT();
        expectedIndex = 0;
        ResumeOutputsAfterUpload ();

        fsUploadFileName.clear();
        fsUploadTempName.clear();
    }

    // DEBUG_END;
    return response;
} // handleFileUpload

//-----------------------------------------------------------------------------
// The upload that took the whole output buffer is over, complete or not: the buffer goes back to the outputs and
// the inputs run again. Nothing to do after an upload that ran in the tail of the buffer.
void c_FileMgr::ResumeOutputsAfterUpload ()
{
    // DEBUG_START;

    if (fsUploadPausedOutputs)
    {
        fsUploadPausedOutputs = false;
        OutputMgr.ClearBuffer ();
        InputMgr.SetOperationalState (true);
        OutputMgr.PauseOutputs (false);
    }

    // DEBUG_END;
} // ResumeOutputsAfterUpload

//-----------------------------------------------------------------------------
// The upload buffer an upload starting now would get while the show keeps running: whole sectors at the end of
// the output buffer behind the configured channels, within the buffer limit. 0 when there are too few of them,
// or too little free heap for the receive bursts on top of a running player: the show then stops for the upload.
uint32_t c_FileMgr::UploadBufferTailSize ()
{
    uint32_t TailSize = min (uint32_t (OutputMgr.GetBufferTailSize () & ~(SD_BLOCK_SIZE - 1)), uint32_t (UPLOAD_TAIL_MAX_BYTES));
    // on the ESP32 the sum of the free pools says little about what one allocation can get: use the largest block
#ifdef ARDUINO_ARCH_ESP32
    uint32_t FreeHeap = ESP.getMaxAllocHeap ();
#else
    uint32_t FreeHeap = ESP.getFreeHeap ();
#endif // def ARDUINO_ARCH_ESP32
    if ((TailSize < UploadKeepPlayingMinBytes) || (FreeHeap < UploadKeepPlayingMinHeap))
    {
        TailSize = 0;
    }
    else if (OutputMgr.IsBufferTailReserved ())
    {
        // an earlier upload still holds the tail: this one gets the whole buffer the old way
        logcon (F ("Upload while another upload holds the output buffer tail. Stopping the outputs for it."));
        TailSize = 0;
    }
    return TailSize;
} // UploadBufferTailSize

//-----------------------------------------------------------------------------
// Asked by FPPDiscovery before it hands over the first chunk of a file, so that it can stop the player first when
// the whole buffer is needed; the decision holds for the file that follows.
bool c_FileMgr::SdFileUploadStopsOutputs ()
{
    fsUploadTailSizeDecision = UploadBufferTailSize ();
    return (0 == fsUploadTailSizeDecision);
} // SdFileUploadStopsOutputs

//-----------------------------------------------------------------------------
void c_FileMgr::handleFileUploadNewFile (const String & filename, uint32_t totalLen)
{
    // DEBUG_START;
    // DEBUG_V ("UploadStart: " + filename);

    // are we terminating the previous upload?
    if (!fsUploadFileName.isEmpty())
    {
        logcon (String (F ("Aborting Previous File Upload For: '")) + fsUploadFileName + String (F ("'")));
        AbortSdFileUpload ();
    }

    // Set up to receive a file. It is written under a temporary name and renamed when it is complete.
    fsUploadStartTime      = millis();
    fsUploadLastProgressMS = fsUploadStartTime;
    fsUploadFileName       = filename;
    fsUploadTempName       = filename + UploadTempSuffix;
    fsUploadPausedOutputs  = false;
    uint32_t FreeHeap      = ESP.getFreeHeap ();
    uint32_t TailSize      = (UINT32_MAX != fsUploadTailSizeDecision) ? fsUploadTailSizeDecision : UploadBufferTailSize ();
    fsUploadTailSizeDecision = UINT32_MAX;

    logcon (String (F ("Upload File: '")) + fsUploadFileName + F ("' Started (") + String (totalLen) + F (" bytes, heap ") + String (FreeHeap) +
            (TailSize ? String (F (", ")) + String (TailSize) + F (" byte buffer, outputs running)") : String (F (", outputs paused)"))));

    DeleteSdFile (fsUploadTempName);

    // Open the file for writing
    OpenSdFile (fsUploadTempName, FileMode::FileWrite, fsUploadFileHandle, -1 /*first access*/);
    int FileListIndex;
    if (-1 == (FileListIndex = FileListFindSdFileHandle (fsUploadFileHandle)))
    {
        logcon (String (F ("WriteSdFileBuf::ERROR::Invalid File Handle: ")) + String (fsUploadFileHandle));
    }
    else
    {
#ifndef SIMULATE_SD
        if (totalLen)
        {
            // Allocate the whole file in one piece up front: the cluster chain is not extended one cluster at a
            // time while the data arrives, and the file is contiguous on the card afterward, which keeps seeks
            // during playback cheap.
            LockSd();
            bool PreAllocated = FileList[FileListIndex].fsFile.preAllocate (totalLen);
            UnLockSd();
            if (!PreAllocated)
            {
                logcon (String (F ("Upload File: '")) + fsUploadFileName + F ("' could not be allocated in one piece (") + String (totalLen) + F (" bytes), writing it piecemeal"));
            }
        }
#endif // ndef SIMULATE_SD
        FileList[FileListIndex].buffer.offset = 0;
        FileList[FileListIndex].buffer.BytesSinceSync = 0;
        FileList[FileListIndex].IsOutputBufferTail = false;
        if (TailSize)
        {
            // The end of the output buffer that no configured output uses holds the data on its way to the
            // card, and the outputs and inputs keep running.
            FileList[FileListIndex].buffer.DataBuffer = OutputMgr.ReserveBufferTail (TailSize);
            FileList[FileListIndex].buffer.size = TailSize;
            FileList[FileListIndex].IsOutputBufferTail = (nullptr != FileList[FileListIndex].buffer.DataBuffer);
        }
        if (!FileList[FileListIndex].IsOutputBufferTail)
        {
            // Not enough room behind the configured channels: the whole output buffer holds the data (it holds a
            // whole SD write buffer, OutputMgr.cpp checks that at compile time) and the outputs pause until the
            // upload is done.
            FileList[FileListIndex].buffer.size = MAX_SD_BUFFER_SIZE;
            FileList[FileListIndex].buffer.DataBuffer = OutputMgr.ISR_GetBufferAddress();
            fsUploadPausedOutputs = true;
            OutputMgr.PauseOutputs(true);
            InputMgr.SetOperationalState(false);
            OutputMgr.ClearBuffer();
        }
        // DEBUG_V(String("Buffer Size: ") + String(FileList[FileListIndex].buffer.size));
    }

    // DEBUG_END;

} // handleFileUploadNewFile

//-----------------------------------------------------------------------------
void c_FileMgr::BuildDefaultFseqList ()
{
    // DEBUG_START;

    JsonDocument jsonDoc;
    jsonDoc.to<JsonObject>();
    JsonWrite(jsonDoc, "SdCardPresent", false);
    JsonWrite(jsonDoc, "totalBytes", 0);
    JsonWrite(jsonDoc, "usedBytes", 0);
    JsonWrite(jsonDoc, "numFiles", 0);
    jsonDoc["files"].to<JsonArray> ();
    SaveFlashFile(String(CN_fseqfilelist) + F(".json"), jsonDoc);

    // DEBUG_END;

    return;
} // BuildDefaultFseqList

//-----------------------------------------------------------------------------
bool c_FileMgr::SeekSdFile(const FileId & FileHandle, uint64_t position, SeekMode Mode)
{
    // DEBUG_START;

    // DEBUG_V(String("FileHandle: ") + String(FileHandle));
    // DEBUG_V(String("  position: ") + String(position));
    // DEBUG_V(String("      Mode: ") + String(uint32_t(Mode)));

    bool response = false;
    int FileListIndex;
    do // once
    {
        if (-1 == (FileListIndex = FileListFindSdFileHandle (FileHandle)))
        {
            logcon (String (F ("SeekSdFile::ERROR::Invalid File Handle: ")) + String (FileHandle));
            break;
        }

        LockSd();
        switch(Mode)
        {
            case SeekMode::SeekSet:
            {
                response = FileList[FileListIndex].fsFile.seek (position);
                break;
            }
            case SeekMode::SeekEnd:
            {
                uint64_t EndPosition = FileList[FileListIndex].fsFile.size();
                response = FileList[FileListIndex].fsFile.seek (EndPosition - position);
                break;
            }
            case SeekMode::SeekCur:
            {
                uint64_t CurrentPosition = FileList[FileListIndex].fsFile.position();
                response = FileList[FileListIndex].fsFile.seek (CurrentPosition + position);
                break;
            }
            default:
            {
                logcon("Procedural error. Cannot set seek value");
                break;
            }
        } // end switch mode
        UnLockSd();
    } while(false);

    // DEBUG_END;
    return response;

} // SeekSdFile

//-----------------------------------------------------------------------------
void c_FileMgr::LockSd()
{
    // DEBUG_START;

#ifdef ARDUINO_ARCH_ESP32
    xSemaphoreTake( SdAccessSemaphore, TickType_t(-1) );
#endif // def ARDUINO_ARCH_ESP32

    // DEBUG_END;
} // LockSd

//-----------------------------------------------------------------------------
void c_FileMgr::UnLockSd()
{
    // DEBUG_START;
#ifdef ARDUINO_ARCH_ESP32
    xSemaphoreGive( SdAccessSemaphore );
#endif // def ARDUINO_ARCH_ESP32

    // DEBUG_END;
} // UnLockSd

//-----------------------------------------------------------------------------
void c_FileMgr::AbortSdFileUpload()
{
    // DEBUG_START;

    if(fsUploadFileHandle != INVALID_FILE_HANDLE)
    {
        // DEBUG_FILE_HANDLE (fsUploadFileHandle);
        CloseSdFile(fsUploadFileHandle);
    }

    // the partial file goes away; the previous copy under the real name was never touched
    if (!fsUploadTempName.isEmpty())
    {
        DeleteSdFile (fsUploadTempName);
    }
    fsUploadFileName.clear();
    fsUploadTempName.clear();
    expectedIndex = 0;
    ResumeOutputsAfterUpload ();

    // DEBUG_END;
} // AbortSdFileUpload

//-----------------------------------------------------------------------------
bool c_FileMgr::IsCompressed(String FileName)
{
    // DEBUG_START;
    bool Response = false;

    // DEBUG_V(String("FileName: ") + FileName);
    FileName.toLowerCase();
    Response = ((-1 != FileName.indexOf(F(".zip"))) || (-1 != FileName.indexOf(F(".xlz"))));
    // DEBUG_V(String("Response: ") + String(Response));

    // DEBUG_END;
    return Response;
} // IsCompressed

//-----------------------------------------------------------------------------
void c_FileMgr::GetSdInfo(SdInfo & Response)
{
    Response.MaxSize = SdCardSize;
    // TODO Response.Used = ESP_SD..usedBytes();
    Response.Available = SdCardSize - Response.Used;

} // GetSdInfo

#ifdef DEFAULT_SD_POWER_PIN
//-----------------------------------------------------------------------------
void c_FileMgr::PowerCycleSdCard()
{
    // DEBUG_START;

    pinMode(sd_pwr_pin, OUTPUT);
    digitalWrite(sd_pwr_pin, !sd_pwr_on);
    delay(sd_pwr_dly);
    digitalWrite(sd_pwr_pin, sd_pwr_on);

    // DEBUG_END;
}
#endif // def DEFAULT_SD_POWER_PIN

// create a global instance of the File Manager
c_FileMgr FileMgr;
