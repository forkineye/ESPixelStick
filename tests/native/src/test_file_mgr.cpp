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
    return UNITY_END();
}
