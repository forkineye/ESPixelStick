#include "input_file_test.hpp"

void testInputFPPPlayFileFSM()
{
    const std::string header = readInputProjectFile("include/input/InputFPPRemotePlayFileFsm.hpp");
    const std::string source = readInputProjectFile("src/input/InputFPPRemotePlayFileFsm.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"fsm_PlayFile_state", "fsm_PlayFile_state_Idle", "fsm_PlayFile_state_Starting", "fsm_PlayFile_state_PlayingFile", "fsm_PlayFile_state_Stopping", "fsm_PlayFile_state_Error"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"fsm_PlayFile_state_Idle::Poll", "fsm_PlayFile_state_Starting::Poll", "fsm_PlayFile_state_PlayingFile::Poll", "fsm_PlayFile_state_Stopping::Poll", "fsm_PlayFile_state_Error::Poll"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputFPPPlayFileFSM); return UNITY_END(); }
