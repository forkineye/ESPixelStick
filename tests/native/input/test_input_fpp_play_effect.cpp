#include "input_file_test.hpp"

void testInputFPPPlayEffect()
{
    const std::string header = readInputProjectFile("include/input/InputFPPRemotePlayEffect.hpp");
    const std::string source = readInputProjectFile("src/input/InputFPPRemotePlayEffect.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputFPPRemotePlayEffect", "Start", "Stop", "Sync", "Poll", "GetStatus", "ClearStatistics", "IsIdle"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputFPPRemotePlayEffect::Start", "c_InputFPPRemotePlayEffect::Stop", "c_InputFPPRemotePlayEffect::Sync", "c_InputFPPRemotePlayEffect::Poll", "c_InputFPPRemotePlayEffect::GetStatus", "c_InputFPPRemotePlayEffect::ClearStatistics"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputFPPPlayEffect); return UNITY_END(); }
