#include "input_file_test.hpp"

void testExternalInput()
{
    const std::string header = readInputProjectFile("include/input/externalInput.h");
    const std::string source = readInputProjectFile("src/input/externalInput.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_ExternalInput", "void Init", "void Poll", "void GetConfig", "void GetStatistics", "void ProcessConfig", "fsm_ExternalInput_boot", "fsm_ExternalInput_off_state", "fsm_ExternalInput_on_wait_long_state", "fsm_ExternalInput_wait_for_off_state"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_ExternalInput::Init", "c_ExternalInput::GetConfig", "c_ExternalInput::GetStatistics", "c_ExternalInput::ProcessConfig", "c_ExternalInput::Poll", "c_ExternalInput::ReadInput", "fsm_ExternalInput_boot::Poll", "fsm_ExternalInput_off_state::Poll", "fsm_ExternalInput_on_wait_long_state::Poll", "fsm_ExternalInput_wait_for_off_state::Poll"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testExternalInput); return UNITY_END(); }
