/*
* UnzipFiles.cpp - Output Management class
*
* Project: ESPixelStick - An ESP8266 / ESP32 and E1.31 based pixel driver
* Copyright (c) 2021, 2026 Shelby Merrick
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
#ifdef SUPPORT_UNZIP

#include "UnzipFiles.hpp"
#include "FileMgr.hpp"
#include <TimeLib.h>
//
// Callback functions needed by the unzipLIB to access a file system
// The library has built-in code for memory-to-memory transfers, but needs
// these callback functions to allow using other storage media
//
void * _OpenZipFile(const char *FileName, int32_t *size)
{
    return gUnzipFiles.OpenZipFile(FileName, size);
}

void _CloseZipFile(void *p)
{
    gUnzipFiles.CloseZipFile(p);
}

int32_t _ReadZipFile(void *p, uint8_t *buffer, int32_t length)
{
    return gUnzipFiles.ReadZipFile(p, buffer, length);
}

int32_t _SeekZipFile(void *p, int32_t position, int iType)
{
    return gUnzipFiles.SeekZipFile(p, position, iType);
} // _SeekZipFile

//-----------------------------------------------------------------------------
UnzipFiles::UnzipFiles ()
{
    // DEBUG_START;

    // Up to 16 KB (a quarter of the largest free block at most), aligned to 512 byte SD sectors.
    // The old 5% of the largest block gave a few KB per write.
    BufferSize = min(uint32_t(16 * 1024), uint32_t(ESP.getMaxAllocHeap ()) / 4) & 0xfffffe00;
    if (BufferSize < 1024)
    {
        BufferSize = 1024;
    }
    // DEBUG_V(String("BufferSize: ") + String(BufferSize));

    pOutputBuffer = (uint8_t*)malloc(BufferSize);

    // DEBUG_END;

} // UnzipFiles

//-----------------------------------------------------------------------------
///< deallocate any resources and put the output channels into a safe state
UnzipFiles::~UnzipFiles ()
{
    // DEBUG_START;

    if(pOutputBuffer)
    {
        // DEBUG_V("Release buffer");
        free(pOutputBuffer);
        pOutputBuffer = nullptr;
    }

    // DEBUG_END;

} // ~UnzipFiles

//-----------------------------------------------------------------------------
void UnzipFiles::Run()
{
    // DEBUG_START;

    String FileName = emptyString;

    do
    {
        FeedWDT();
        FileName = emptyString;
        FileMgr.FindFirstZipFile(FileName);
        if(FileName.isEmpty())
        {
            break;
        }

        ProcessZipFile(FileName);

        FileMgr.DeleteSdFile(FileName);

    } while(true);

    // DEBUG_END;
} // Run

//-----------------------------------------------------------------------------
void UnzipFiles::ProcessZipFile(String & ArchiveFileName)
{
    // DEBUG_START;
    char szComment[256], szName[256];
    unz_file_info fi;

    logcon(String("Unzip file: '") + String(ArchiveFileName) + "'");

    int returnCode = zip.openZIP(ArchiveFileName.c_str(), _OpenZipFile, _CloseZipFile, _ReadZipFile, _SeekZipFile);
    if (returnCode == UNZ_OK)
    {
        bool IsSpecialxLightsZipFile = (-1 != ArchiveFileName.indexOf(".xlz"));
        // DEBUG_V(String("IsSpecialxLightsZipFile: ") + String(IsSpecialxLightsZipFile));

        // logcon(String("Opened zip file: '") + FileName + "'");

        // Display the global comment and all of the FileNames within
        // returnCode = zip.getGlobalComment(szComment, sizeof(szComment));
        // logcon(String("Global comment: '") + String(szComment) + "'");
        logcon("Files in this archive:");
        returnCode = zip.gotoFirstFile();
        while (returnCode == UNZ_OK)
        {
            // Process all files contained in the archive
            returnCode = zip.getFileInfo(&fi, szName, sizeof(szName), NULL, 0, szComment, sizeof(szComment));
            if (returnCode == UNZ_OK)
            {
                String ArchiveSubFileName = String(szName);
                String FinalFileName = String(szName);
                // DEBUG_V(String("   ArchiveFileName: ") + ArchiveFileName);
                // DEBUG_V(String("     FinalFileName: ") + FinalFileName);
                // DEBUG_V(String("IsSpecialxLightsZipFile: ") + String(IsSpecialxLightsZipFile));
                if(IsSpecialxLightsZipFile)
                {
                    // DEBUG_V("Modifying File Name");
                    String Temp = ArchiveFileName;
                    Temp.replace(".xlz", ".fseq");
                    // DEBUG_V(String("                   Temp: ") + Temp);
                    if(FinalFileName.equals(Temp))
                    {
                        IsSpecialxLightsZipFile = false;
                    }
                    else
                    {
                        FinalFileName = Temp;
                    }
                }
                // DEBUG_V(String("IsSpecialxLightsZipFile: ") + String(IsSpecialxLightsZipFile));
                // DEBUG_V(String("     ArchiveSubFileName: ") + ArchiveSubFileName);
                // DEBUG_V(String("          FinalFileName: ") + FinalFileName);

                c_FileMgr::SdInfo info;
                FileMgr.GetSdInfo(info);
                // DEBUG_V(String("Uncompressed Size: ") + String(fi.uncompressed_size));
                // DEBUG_V(String("SD unused Size: ") + String(info.Available));
                if(fi.uncompressed_size + 100 > info.Available)
                {
                    logcon (String(CN_stars) + F("Cannot unzip '") + FinalFileName + F("'. Not enough room on the SD card") + CN_stars);
                    break;
                }
                tmElements_t FileDate = {0,0,0,0,0,0,0};
                DosDateToTmuDate (fi.dosDate, &FileDate);
                setTime(makeTime(FileDate));
                FeedWDT();

                FileMgr.DeleteSdFile(FinalFileName);

                ProcessCurrentFileInZip(fi, ArchiveSubFileName);

                if(IsSpecialxLightsZipFile)
                {
                    // DEBUG_V(String("Rename '") + ArchiveSubFileName + "' to '" + FinalFileName);
                    FileMgr.RenameSdFile(ArchiveSubFileName, FinalFileName);
                    // only a single file is alowed in an xlz zip file.
                    break;
                }
            }
            returnCode = zip.gotoNextFile();
        } // while more files...
        zip.closeZIP();
        // DEBUG_V("No more files in the zip");
    }
    else
    {
        logcon("Could not open zip file.");
    }

    // DEBUG_END;
} // Run

//-----------------------------------------------------------------------------
void UnzipFiles::ProcessCurrentFileInZip(unz_file_info & fi, String & FileName)
{
    // DEBUG_START;
    // DEBUG_V(String("open Filename: ") + FileName);

    int BytesRead = 0;
    uint32_t TotalBytesWritten = 0;

    logcon(String("Uncompressing '") + FileName + "'" +
    " - " + String(fi.compressed_size, DEC) +
    "/" + String(fi.uncompressed_size, DEC) + " Started.\n");

    do // once
    {
        int ReturnCode = zip.openCurrentFile();
        if(ReturnCode != UNZ_OK)
        {
            // DEBUG_V(String("ReturnCode: ") + String(ReturnCode));
            logcon(FileName + F(" Failed."));
            break;
        }

        c_FileMgr::FileId FileHandle;
        FileMgr.OpenSdFile(FileName, c_FileMgr::FileMode::FileWrite, FileHandle, -1);
        if(FileHandle == c_FileMgr::INVALID_FILE_HANDLE)
        {
            zip.closeCurrentFile();
            logcon(String("Could not open '") + FileName + "' for writting");
            break;
        }

        uint32_t StartTimeMs = millis();
        uint32_t NextProgressReport = 0;
        do
        {
            FeedWDT();
            BytesRead = zip.readCurrentFile(pOutputBuffer, BufferSize);
            // DEBUG_V(String("BytesRead: ") + String(BytesRead));
            if(BytesRead < 0)
            {
                logcon(String(F("Failed to read data from the archive for '")) + FileName + F("'. Error: ") + String(BytesRead));
                break;
            }
            if(0 == BytesRead)
            {
                break;
            }
            if(uint64_t(BytesRead) != FileMgr.WriteSdFileStream(FileHandle, pOutputBuffer, uint64_t(BytesRead)))
            {
                logcon(String(F("Failed to write data to '")) + FileName + "'");
                break;
            }
            TotalBytesWritten += BytesRead;
            // Report every 256 KB instead of after every block.
            if(TotalBytesWritten >= NextProgressReport)
            {
                LOG_PORT.println(String("\033[Fprogress: ") + String(TotalBytesWritten) + "/" + String(fi.uncompressed_size, DEC));
                LOG_PORT.flush();
                NextProgressReport = TotalBytesWritten + (256 * 1024);
            }

        } while (true);

        // DEBUG_FILE_HANDLE (FileHandle);
        FileMgr.CloseSdFile(FileHandle);
        zip.closeCurrentFile();
        uint32_t ElapsedMs = millis() - StartTimeMs;
        logcon(FileName + F(" - Done. ") + String(TotalBytesWritten) + F(" bytes in ") + String(ElapsedMs / 1000.0, 1) + F(" s, buffer ") + String(BufferSize) + F(" bytes."));
    } while(false);

    // DEBUG_V(String("Close Filename: ") + FileName);
    // DEBUG_END;
} // ProcessCurrentFileInZip

//-----------------------------------------------------------------------------
void * UnzipFiles::OpenZipFile(const char *FileName, int32_t *size)
{
    // DEBUG_START;
    // DEBUG_V(String("  FileName: '") + String(FileName) + "'");

    c_FileMgr::FileId FileHandle = c_FileMgr::INVALID_FILE_HANDLE;
    FileMgr.OpenSdFile(FileName, c_FileMgr::FileMode::FileRead, FileHandle, -1);
    if(FileHandle == c_FileMgr::INVALID_FILE_HANDLE)
    {
        logcon(String("Could not open file for unzipping: '") + FileName + "'");
    }
    else
    {
        *size = int32_t(FileMgr.GetSdFileSize(FileHandle));
    }

    // DEBUG_V(String("FileHandle: ") + String(FileHandle));
    // DEBUG_V(String("      size: ") + String(*size));

    SeekPosition = 0;

    // DEBUG_END;
    return (void *)FileHandle;

} // OpenZipFile

//-----------------------------------------------------------------------------
void UnzipFiles::CloseZipFile(void *p)
{
    // DEBUG_START;

    // DEBUG_V(String("         p: 0x") + String(uint32_t(p), HEX));

    c_FileMgr::FileId FileHandle = (c_FileMgr::FileId)(((ZIPFILE *)p)->fHandle);
    // DEBUG_V(String("FileHandle: ") + String(FileHandle));

    // DEBUG_FILE_HANDLE (FileHandle);
    FileMgr.CloseSdFile(FileHandle);
    SeekPosition = 0;

    // DEBUG_END;
} // CloseZipFile

//-----------------------------------------------------------------------------
int32_t UnzipFiles::ReadZipFile(void *p, uint8_t *buffer, int32_t length)
{
    // DEBUG_START;

    // DEBUG_V(String("         p: 0x") + String(uint32_t(p), HEX));

    c_FileMgr::FileId FileHandle = (c_FileMgr::FileId)(((ZIPFILE *)p)->fHandle);
    // DEBUG_V(String("FileHandle: ") + String(FileHandle));

    // DEBUG_FILE_HANDLE(FileHandle);
    size_t BytesRead = FileMgr.ReadSdFile(FileHandle, buffer, length, SeekPosition);
    // DEBUG_V(String(" BytesRead: ") + String(BytesRead));

    SeekPosition += BytesRead;

    // DEBUG_END;
    return BytesRead;

} // ReadZipFile

//-----------------------------------------------------------------------------
int32_t UnzipFiles::SeekZipFile(void *p, int32_t position, int iType)
{
    // DEBUG_START;
    SeekPosition = position;
    // DEBUG_V(String("         p: 0x") + String(uint32_t(p), HEX));

    // DEBUG_V(String("FileHandle: ") + String((c_FileMgr::FileId)(((ZIPFILE *)p)->fHandle)));
    // DEBUG_V(String("  Position: ") + String(position));
    // DEBUG_V(String("     iType: ") + String(iType));

    // DEBUG_END;
    return SeekPosition; // FileMgr.SeekSdFile(FileHandle, position, SeekMode(iType));
} // SeekZipFile

void UnzipFiles::DosDateToTmuDate(uint32_t DosDate, tmElements_t *ptm)
{
    // Extract DOS DATE (high 16 bits)
    uint16_t date = uint16_t(DosDate >> 16);

    uint16_t day   =  date        & 0x1F;       // 1–31
    uint16_t month = (date >> 5)  & 0x0F;       // 1–12
    uint16_t year  = (date >> 9)  & 0x7F;       // years since 1980

    // Extract DOS TIME (low 16 bits)
    uint16_t time  = uint16_t(DosDate & 0xFFFF);

    uint16_t hour   = (time >> 11) & 0x1F;      // 0–23
    uint16_t minute = (time >> 5)  & 0x3F;      // 0–59
    uint16_t second = (time & 0x1F) * 2;        // stored in 2-sec increments

    // DOS spec allows month 0 for "invalid" → clamp to 1
    if (month < 1) month = 1;
    if (month > 12) month = 12;

    if (day < 1) day = 1;
    if (day > 31) day = 31;

    if (hour > 23) hour = 23;
    if (minute > 59) minute = 59;
    if (second > 59) second = 59;

    // Convert the fields into TimeLib format
    ptm->Day    = (uInt)day;
    ptm->Month  = (uInt)month;                         // TimeLib expects 1–12
    ptm->Year   = (uInt)CalendarYrToTm(1980 + year);   // Convert to tmElements_t year

    ptm->Hour   = (uInt)hour;
    ptm->Minute = (uInt)minute;
    ptm->Second = (uInt)second;
/*
    // DEBUG_V(String("Year: ") + String(tmYearToCalendar(FileDate.Year)));
    // DEBUG_V(String("Month: ") + String(FileDate.Month));
    // DEBUG_V(String("Day: ") + String(FileDate.Day));
    // DEBUG_V(String("Hour: ") + String(FileDate.Hour));
    // DEBUG_V(String("Minute: ") + String(FileDate.Minute));
    // DEBUG_V(String("Second: ") + String(FileDate.Second));
*/
} // DosDateToTmuDate

UnzipFiles gUnzipFiles;

#endif // def SUPPORT_UNZIP
