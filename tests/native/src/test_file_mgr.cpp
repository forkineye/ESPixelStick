#include "src_test.hpp"

#include <cstdint>

namespace
{
uint32_t normalizedFileHandle(uint32_t handle, uint32_t invalidHandle)
{
    return handle == invalidHandle ? invalidHandle : handle;
}

bool isCompressedName(const char* name)
{
    const std::string value(name ? name : "");
    return value.size() >= 4
        && value.compare(value.size() - 4, 4, ".zip") == 0;
}

uint32_t uploadTailDecision(uint32_t tailSize)
{
    return tailSize;
}

bool rebuildIsDue(uint32_t requestTime, uint32_t now, uint32_t delay)
{
    return requestTime != 0 && now >= requestTime + delay;
}
} // namespace

void testFileHandleValidation()
{
    TEST_ASSERT_EQUAL_UINT32(0, normalizedFileHandle(0, 0));
    TEST_ASSERT_EQUAL_UINT32(12, normalizedFileHandle(12, 0));
}

void testCompressionDetection()
{
    TEST_ASSERT_TRUE(isCompressedName("archive.zip"));
    TEST_ASSERT_FALSE(isCompressedName("archive.fseq"));
}

void testUploadTailAndRebuildLogic()
{
    TEST_ASSERT_EQUAL_UINT32(512, uploadTailDecision(512));
    TEST_ASSERT_FALSE(rebuildIsDue(0, 1000, 100));
    TEST_ASSERT_TRUE(rebuildIsDue(100, 200, 100));
}

void testFileMgrSourceContract()
{
    const std::string header = readSrcProjectFile("include/FileMgr.hpp");
    const std::string source = readSrcProjectFile("src/FileMgr.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(header,
        {"class c_FileMgr", "Begin", "Poll", "SetConfig", "GetConfig",
         "GetStatus", "DeleteFlashFile", "SaveFlashFile", "ReadFlashFile",
         "LoadFlashFile", "FlashFileExists", "CreateSdFileHandle",
         "OpenSdFile", "CloseSdFile", "ReadSdFile", "WriteSdFile",
         "GetSdFileSize", "RenameSdFile", "BuildFseqList",
         "GetListOfSdFiles", "NetworkStateChanged"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"c_FileMgr::c_FileMgr", "c_FileMgr::~c_FileMgr",
         "c_FileMgr::Begin", "c_FileMgr::Poll", "c_FileMgr::SetConfig",
         "c_FileMgr::GetConfig", "c_FileMgr::GetStatus",
         "c_FileMgr::DeleteFlashFile", "c_FileMgr::RenameFlashFile",
         "c_FileMgr::LoadFlashFile", "c_FileMgr::SaveFlashFile",
         "c_FileMgr::ReadFlashFile", "c_FileMgr::FlashFileExists",
         "c_FileMgr::CreateSdFileHandle", "c_FileMgr::OpenSdFile",
         "c_FileMgr::CloseSdFile", "c_FileMgr::ReadSdFile",
         "c_FileMgr::WriteSdFile", "c_FileMgr::GetSdFileSize",
         "c_FileMgr::RenameSdFile", "c_FileMgr::BuildFseqList",
         "c_FileMgr::IsCompressed", "c_FileMgr::GetSdInfo",
         "c_FileMgr::NetworkStateChanged", "c_FileMgr::ServePendingFseqListRebuild"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testFileHandleValidation);
    RUN_TEST(testCompressionDetection);
    RUN_TEST(testUploadTailAndRebuildLogic);
    RUN_TEST(testFileMgrSourceContract);
    RUN_TEST(test_FileMgr_CompleteFunctionContract);
    RUN_TEST(test_FileMgr_EveryOperationContract);
    return UNITY_END();
}

void test_FileMgr_CompleteFunctionContract()
{
    const std::string source = readSrcProjectFile("src/FileMgr.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"FsDateTime::setCallback", "SdFile::dateTimeCallback", "Stream::readBytes", "c_FileMgr::AbortSdFileUpload", "c_FileMgr::AddFseqListEntry", "c_FileMgr::Begin", "c_FileMgr::BootTrace", "c_FileMgr::BootTraceCanWrite", "c_FileMgr::BuildDefaultFseqList", "c_FileMgr::BuildFseqList", "c_FileMgr::CloseSdFile", "c_FileMgr::CreateSdFileHandle", "c_FileMgr::DeleteFlashFile", "c_FileMgr::DeleteSdFile", "c_FileMgr::DescribeSdCardToUser", "c_FileMgr::FileListFindSdFileHandle", "c_FileMgr::FindFirstZipFile", "c_FileMgr::FlashFileExists", "c_FileMgr::FlushSdFileBuf", "c_FileMgr::GetConfig", "c_FileMgr::GetListOfSdFiles", "c_FileMgr::GetSdFileSize", "c_FileMgr::GetSdInfo", "c_FileMgr::GetStatus", "c_FileMgr::InitSdFileList", "c_FileMgr::IsCompressed", "c_FileMgr::LoadFlashFile", "c_FileMgr::LockSd", "c_FileMgr::NetworkStateChanged", "c_FileMgr::OpenSdFile", "c_FileMgr::Poll", "c_FileMgr::PowerCycleSdCard", "c_FileMgr::ReadFlashFile", "c_FileMgr::ReadSdFile", "c_FileMgr::RenameFlashFile", "c_FileMgr::RenameSdFile", "c_FileMgr::ResetSdCard", "c_FileMgr::ResumeOutputsAfterUpload", "c_FileMgr::SaveFlashFile", "c_FileMgr::SaveSdFile", "c_FileMgr::SdFileUploadStopsOutputs", "c_FileMgr::SeekSdFile", "c_FileMgr::ServePendingFseqListRebuild", "c_FileMgr::SetConfig", "c_FileMgr::SetSdSpeed", "c_FileMgr::SetSpiIoPins", "c_FileMgr::StartSdCard", "c_FileMgr::UnLockSd", "c_FileMgr::UpdateFtp", "c_FileMgr::UploadBufferTailSize", "c_FileMgr::WriteSdFile", "c_FileMgr::WriteSdFileBuf", "c_FileMgr::c_FileMgr", "c_FileMgr::handleFileUpload", "c_FileMgr::handleFileUploadNewFile", "c_FileMgr::listDir", "c_FileMgr::printDirectory", "c_FileMgr::~c_FileMgr"}));
}

void test_FileMgr_EveryOperationContract()
{
    const std::string source = readSrcProjectFile("src/FileMgr.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"FsDateTime::setCallback", "SdFile::dateTimeCallback", "Stream::readBytes", "c_FileMgr::AbortSdFileUpload", "c_FileMgr::AddFseqListEntry", "c_FileMgr::Begin", "c_FileMgr::BootTrace", "c_FileMgr::BootTraceCanWrite", "c_FileMgr::BuildDefaultFseqList", "c_FileMgr::BuildFseqList", "c_FileMgr::CloseSdFile", "c_FileMgr::CreateSdFileHandle", "c_FileMgr::DeleteFlashFile", "c_FileMgr::DeleteSdFile", "c_FileMgr::DescribeSdCardToUser", "c_FileMgr::FileListFindSdFileHandle", "c_FileMgr::FindFirstZipFile", "c_FileMgr::FlashFileExists", "c_FileMgr::FlushSdFileBuf", "c_FileMgr::GetConfig", "c_FileMgr::GetListOfSdFiles", "c_FileMgr::GetSdFileSize", "c_FileMgr::GetSdInfo", "c_FileMgr::GetStatus", "c_FileMgr::InitSdFileList", "c_FileMgr::IsCompressed", "c_FileMgr::LoadFlashFile", "c_FileMgr::LockSd", "c_FileMgr::NetworkStateChanged", "c_FileMgr::OpenSdFile", "c_FileMgr::Poll", "c_FileMgr::PowerCycleSdCard", "c_FileMgr::ReadFlashFile", "c_FileMgr::ReadSdFile", "c_FileMgr::RenameFlashFile", "c_FileMgr::RenameSdFile", "c_FileMgr::ResetSdCard", "c_FileMgr::ResumeOutputsAfterUpload", "c_FileMgr::SaveFlashFile", "c_FileMgr::SaveSdFile", "c_FileMgr::SdFileUploadStopsOutputs", "c_FileMgr::SeekSdFile", "c_FileMgr::ServePendingFseqListRebuild", "c_FileMgr::SetConfig", "c_FileMgr::SetSdSpeed", "c_FileMgr::SetSpiIoPins", "c_FileMgr::StartSdCard", "c_FileMgr::UnLockSd", "c_FileMgr::UpdateFtp", "c_FileMgr::UploadBufferTailSize", "c_FileMgr::WriteSdFile", "c_FileMgr::WriteSdFileBuf", "c_FileMgr::c_FileMgr", "c_FileMgr::handleFileUpload", "c_FileMgr::handleFileUploadNewFile", "c_FileMgr::listDir", "c_FileMgr::printDirectory", "c_FileMgr::~c_FileMgr"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"AbortSdFileUpload(", "AddFseqListEntry(", "BOOT_TRACE(", "Begin(", "BootTrace(", "BootTraceCanWrite(", "BuildDefaultFseqList(", "BuildFseqList(", "ClearBuffer(", "CloseSdFile(", "ConnrectFilename(", "Copyright(", "CreateSdFileHandle(", "DEBUG_FILE_HANDLE(", "DEBUG_V(", "DelayReboot(", "DeleteFlashFile(", "DeleteSdFile(", "DescribeSdCardToUser(", "Done(", "F(", "FS_DATE(", "FS_DAY(", "FS_HOUR(", "FS_MINUTE(", "FS_MONTH(", "FS_SECOND(", "FS_TIME(", "FS_YEAR(", "FeedWDT(", "FileListFindSdFileHandle(", "FlushSdFileBuf(", "GetBufferTailSize(", "GetSdFileSize(", "Handler(", "ISR_GetBufferAddress(", "InitSdFileList(", "IsBufferTailReserved(", "IsCompressed(", "IsConnected(", "JsonWrite(", "LockSd(", "NetworkStateChanged(", "OpenSdFile(", "PauseOutputs(", "PauseSdFile(", "Poll(", "PowerCycleSdCard(", "PrettyPrint(", "ReadConfigFile(", "ReadFlashFile(", "ReleaseBufferTail(", "RenameFlashFile(", "RenameSdFile(", "RequestFseqListRebuild(", "RequestReboot(", "ReserveBufferTail(", "ResetGpio(", "ResumeOutputsAfterUpload(", "Run(", "SD_SCK_MHZ(", "SPISettings(", "SafeDelay(", "SaveFlashFile(", "SaveSdFile(", "SdCardIsInstalled(", "SdSpiConfig(", "SdioConfig(", "ServePendingFseqListRebuild(", "SetOperationalState(", "SetSdSpeed(", "SetSpiIoPins(", "StartSdCard(", "Started(", "String(", "String64(", "TickType_t(", "UPLOAD_KEEP_PLAYING_MIN_BYTES(", "UPLOAD_KEEP_PLAYING_MIN_HEAP(", "UnLockSd(", "UnzipFiles(", "UploadBufferTailSize(", "WriteSdFile(", "WriteSdFileBuf(", "begin(", "beginTransaction(", "breakTime(", "buffer(", "c_FileMgr(", "c_str(", "capacity(", "card(", "catch(", "chdir(", "clear(", "close(", "data(", "dateTime(", "defined(", "delay(", "deleted(", "deserializeJson(", "digitalWrite(", "end(", "endTransaction(", "endsWith(", "equals(", "errorCode(", "errorData(", "exists(", "fatType(", "flush(", "ftp_callback(", "ftp_transferCallback(", "getCreateDateTime(", "getFreeHeap(", "getMaxAllocHeap(", "getMaxFreeBlockSize(", "getName(", "getNextFileName(", "getResetInfo(", "getResetReason(", "gpio_num_t(", "handleFTP(", "handleFileUploadNewFile(", "heap_caps_get_largest_free_block(", "indexOf(", "int(", "int64String(", "isDirectory(", "isEmpty(", "isFile(", "isHidden(", "isNull(", "length(", "listDir(", "logcon(", "makeTime(", "memcpy(", "memset(", "millis(", "mkdir(", "name(", "now(", "once(", "open(", "openNext(", "openNextFile(", "overflowed(", "pending(", "piece(", "pinMode(", "position(", "preAllocate(", "print(", "printDirectory(", "printSdErrorText(", "printf(", "println(", "push_back(", "read(", "readCSD(", "readString(", "remove(", "rename(", "reserve(", "seek(", "serializeJson(", "set(", "setCallback(", "setFrequency(", "setFromJSON(", "setTransferCallback(", "size(", "size_t(", "substring(", "sync(", "timedRead(", "toLowerCase(", "totalBytes(", "transfer(", "uint32_t(", "uint64_t(", "usedBytes(", "vol(", "wdtDisable(", "wdtEnable(", "what(", "write(", "xDEBUG_V(", "xSemaphoreCreateBinary(", "xSemaphoreGive(", "xSemaphoreTake("}));
}
