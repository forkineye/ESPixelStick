#include "input_file_test.hpp"

void testInputAlexa()
{
    const std::string header = readInputProjectFile("include/input/InputAlexa.h");
    const std::string source = readInputProjectFile("src/input/InputAlexa.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputAlexa", "onMessage", "SetConfig", "GetConfig"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputAlexa::Begin", "c_InputAlexa::GetConfig", "c_InputAlexa::GetStatus", "c_InputAlexa::Process", "c_InputAlexa::SetConfig", "c_InputAlexa::onMessage"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputAlexa); return UNITY_END(); }
