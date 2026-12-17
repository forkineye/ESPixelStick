#include "input_file_test.hpp"

void testInputFPPPlayFile()
{
    const std::string header = readInputProjectFile("include/input/InputFPPRemotePlayFile.hpp");
    const std::string source = readInputProjectFile("src/input/InputFPPRemotePlayFile.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputFPPRemotePlayFile", "ParseFseqFile", "ReadFile", "CalculateFrameId", "UpdateElapsedPlayTimeMS", "ClearControlFileInfo"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputFPPRemotePlayFile::Start", "c_InputFPPRemotePlayFile::Stop", "c_InputFPPRemotePlayFile::Sync", "c_InputFPPRemotePlayFile::Poll", "c_InputFPPRemotePlayFile::GetStatus", "c_InputFPPRemotePlayFile::UpdateElapsedPlayTimeMS", "c_InputFPPRemotePlayFile::CalculateFrameId", "c_InputFPPRemotePlayFile::ParseFseqFile", "c_InputFPPRemotePlayFile::ReadFile"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputFPPPlayFile); return UNITY_END(); }
