#include "input_file_test.hpp"

void testInputFPPRemote()
{
    const std::string header = readInputProjectFile("include/input/InputFPPRemote.h");
    const std::string source = readInputProjectFile("src/input/InputFPPRemote.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputFPPRemote", "StartPlayingLocalFile", "StartPlayingRemoteFile", "PlayingFile", "PlayingRemoteFile", "FppStopRemoteFilePlay"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputFPPRemote::Begin", "c_InputFPPRemote::Process", "c_InputFPPRemote::ProcessButtonActions", "c_InputFPPRemote::SetConfig", "c_InputFPPRemote::StartPlayingLocalFile", "c_InputFPPRemote::StartPlayingRemoteFile", "c_InputFPPRemote::FppStopRemoteFilePlay", "c_InputFPPRemote::FppSyncRemoteFilePlay", "c_InputFPPRemote::IsIdle"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputFPPRemote); return UNITY_END(); }
