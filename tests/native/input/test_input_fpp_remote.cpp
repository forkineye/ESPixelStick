#include "input_file_test.hpp"

void testInputFPPRemote()
{
    const std::string header = readInputProjectFile("include/input/InputFPPRemote.h");
    const std::string source = readInputProjectFile("src/input/InputFPPRemote.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputFPPRemote", "StartPlayingLocalFile", "StartPlayingRemoteFile", "PlayingFile", "PlayingRemoteFile", "FppStopRemoteFilePlay"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputFPPRemote::Begin", "c_InputFPPRemote::Process", "c_InputFPPRemote::ProcessButtonActions", "c_InputFPPRemote::SetConfig", "c_InputFPPRemote::StartPlayingLocalFile", "c_InputFPPRemote::StartPlayingRemoteFile", "c_InputFPPRemote::FppStopRemoteFilePlay", "c_InputFPPRemote::FppSyncRemoteFilePlay", "c_InputFPPRemote::IsIdle"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputFPPRemote); return UNITY_END(); }

void test_InputFPPRemote_CompleteFunctionContract()
{
    const std::string source = readInputProjectFile("src/input/InputFPPRemote.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputCommon::SetBlankTimerIsRunning", "c_InputFPPRemote::AllowedToPlayRemoteFile", "c_InputFPPRemote::Begin", "c_InputFPPRemote::ClearStatistics", "c_InputFPPRemote::FppStopRemoteFilePlay", "c_InputFPPRemote::FppSyncRemoteFilePlay", "c_InputFPPRemote::GetConfig", "c_InputFPPRemote::GetFppRemotePlayStatus", "c_InputFPPRemote::GetStatus", "c_InputFPPRemote::IsIdle", "c_InputFPPRemote::IsPlayingFile", "c_InputFPPRemote::PlayNextFile", "c_InputFPPRemote::PlayingFile", "c_InputFPPRemote::PlayingRemoteFile", "c_InputFPPRemote::Poll", "c_InputFPPRemote::Process", "c_InputFPPRemote::ProcessButtonActions", "c_InputFPPRemote::SetBlankTimerIsRunning", "c_InputFPPRemote::SetBufferInfo", "c_InputFPPRemote::SetConfig", "c_InputFPPRemote::SetOperationalState", "c_InputFPPRemote::StartPlaying", "c_InputFPPRemote::StartPlayingLocalFile", "c_InputFPPRemote::StartPlayingRemoteFile", "c_InputFPPRemote::StopPlaying", "c_InputFPPRemote::c_InputFPPRemote", "c_InputFPPRemote::validateConfiguration", "c_InputFPPRemote::~c_InputFPPRemote"}));
}

void test_InputFPPRemote_EveryOperationContract()
{
    const std::string source = readInputProjectFile("src/input/InputFPPRemote.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputCommon::SetBlankTimerIsRunning", "c_InputFPPRemote::AllowedToPlayRemoteFile", "c_InputFPPRemote::Begin", "c_InputFPPRemote::ClearStatistics", "c_InputFPPRemote::FppStopRemoteFilePlay", "c_InputFPPRemote::FppSyncRemoteFilePlay", "c_InputFPPRemote::GetConfig", "c_InputFPPRemote::GetFppRemotePlayStatus", "c_InputFPPRemote::GetStatus", "c_InputFPPRemote::IsIdle", "c_InputFPPRemote::IsPlayingFile", "c_InputFPPRemote::PlayNextFile", "c_InputFPPRemote::PlayingFile", "c_InputFPPRemote::PlayingRemoteFile", "c_InputFPPRemote::Poll", "c_InputFPPRemote::Process", "c_InputFPPRemote::ProcessButtonActions", "c_InputFPPRemote::SetBlankTimerIsRunning", "c_InputFPPRemote::SetBufferInfo", "c_InputFPPRemote::SetConfig", "c_InputFPPRemote::SetOperationalState", "c_InputFPPRemote::StartPlaying", "c_InputFPPRemote::StartPlayingLocalFile", "c_InputFPPRemote::StartPlayingRemoteFile", "c_InputFPPRemote::StopPlaying", "c_InputFPPRemote::c_InputFPPRemote", "c_InputFPPRemote::validateConfiguration", "c_InputFPPRemote::~c_InputFPPRemote"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"AllocatePlayer(", "AllowedToPlayRemoteFile(", "ClassType(", "ClearBuffer(", "ClearFileNames(", "ClearStatistics(", "Copyright(", "DEBUG_V(", "DeAllocatePlayer(", "Disable(", "Enable(", "F(", "FeedWDT(", "ForgetInputFPPRemotePlayFile(", "FppStopRemoteFilePlay(", "GetConfig(", "GetFileName(", "GetInputChannelId(", "GetListOfSdFiles(", "GetPlayedFileCount(", "GetStatus(", "IsIdle(", "JsonWrite(", "PlayNextFile(", "PlayingFile(", "PlayingRemoteFile(", "Poll(", "RegisterFPPRemoteCallback(", "SafeDelay(", "SafeStrncpy(", "SetBackgroundFileName(", "SetConfig(", "SetInputFPPRemotePlayFile(", "SetOperationalState(", "SetPlayedFileCount(", "SetSendFppSync(", "SetSyncOffsetMS(", "Start(", "StartPlaying(", "StartPlayingLocalFile(", "StartPlayingRemoteFile(", "Stop(", "StopPlaying(", "String(", "Sync(", "begin(", "c_InputCommon(", "c_InputFPPRemote(", "c_InputFPPRemotePlayItem(", "c_str(", "clear(", "end(", "equals(", "indexOf(", "isEmpty(", "lastIndexOf(", "logcon(", "memset(", "new(", "onMessage(", "setFromJSON(", "shrink_to_fit(", "size(", "static_assert(", "stopped(", "substring(", "uint32_t(", "xDEBUG_V("}));
}
