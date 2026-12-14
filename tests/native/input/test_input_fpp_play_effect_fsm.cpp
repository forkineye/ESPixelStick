#include "input_file_test.hpp"

void testInputFPPPlayEffectFSM()
{
    const std::string header = readInputProjectFile("include/input/InputFPPRemotePlayEffectFsm.hpp");
    const std::string source = readInputProjectFile("src/input/InputFPPRemotePlayEffectFsm.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"fsm_PlayEffect_state", "fsm_PlayEffect_state_Idle", "fsm_PlayEffect_state_PlayingEffect"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"fsm_PlayEffect_state_Idle::Poll", "fsm_PlayEffect_state_Idle::Init", "fsm_PlayEffect_state_Idle::Start", "fsm_PlayEffect_state_Idle::Stop", "fsm_PlayEffect_state_PlayingEffect::Poll", "fsm_PlayEffect_state_PlayingEffect::Init", "fsm_PlayEffect_state_PlayingEffect::Start", "fsm_PlayEffect_state_PlayingEffect::Stop"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputFPPPlayEffectFSM); return UNITY_END(); }
