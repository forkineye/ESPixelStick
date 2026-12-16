#include "input_file_test.hpp"

void testInputFPPPlayListFSM()
{
    const std::string header = readInputProjectFile("include/input/InputFPPRemotePlayListFsm.hpp");
    const std::string source = readInputProjectFile("src/input/InputFPPRemotePlayListFsm.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"fsm_PlayList_state", "fsm_PlayList_state_WaitForStart", "fsm_PlayList_state_Idle", "fsm_PlayList_state_PlayingFile", "fsm_PlayList_state_PlayingEffect", "fsm_PlayList_state_Paused"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"fsm_PlayList_state_WaitForStart::Poll", "fsm_PlayList_state_Idle::Poll", "fsm_PlayList_state_PlayingFile::Poll", "fsm_PlayList_state_PlayingEffect::Poll", "fsm_PlayList_state_Paused::Poll"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputFPPPlayListFSM); return UNITY_END(); }
