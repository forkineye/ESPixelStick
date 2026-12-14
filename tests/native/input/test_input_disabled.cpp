#include "input_file_test.hpp"

void testInputDisabled()
{
    const std::string header = readInputProjectFile("include/input/InputDisabled.hpp");
    const std::string source = readInputProjectFile("src/input/InputDisabled.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputDisabled", "c_InputDisabled", "SetConfig", "GetConfig", "Process"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputDisabled::c_InputDisabled", "c_InputDisabled::Begin", "c_InputDisabled::SetConfig", "c_InputDisabled::GetConfig", "c_InputDisabled::Process"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputDisabled); return UNITY_END(); }
