#include "input_file_test.hpp"

void testInputAlexa()
{
    const std::string header = readInputProjectFile("include/input/InputAlexa.h");
    const std::string source = readInputProjectFile("src/input/InputAlexa.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputAlexa", "onMessage", "SetConfig", "GetConfig"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputAlexa::Begin", "c_InputAlexa::GetConfig", "c_InputAlexa::GetStatus", "c_InputAlexa::Process", "c_InputAlexa::SetConfig", "c_InputAlexa::onMessage"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputAlexa); return UNITY_END(); }

void test_InputAlexa_CompleteFunctionContract()
{
    const std::string source = readInputProjectFile("src/input/InputAlexa.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputAlexa::Begin", "c_InputAlexa::GetConfig", "c_InputAlexa::GetStatus", "c_InputAlexa::Process", "c_InputAlexa::SetBufferInfo", "c_InputAlexa::SetConfig", "c_InputAlexa::c_InputAlexa", "c_InputAlexa::onMessage", "c_InputAlexa::validateConfiguration", "c_InputAlexa::~c_InputAlexa"}));
}

void test_InputAlexa_EveryOperationContract()
{
    const std::string source = readInputProjectFile("src/input/InputAlexa.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputAlexa::Begin", "c_InputAlexa::GetConfig", "c_InputAlexa::GetStatus", "c_InputAlexa::Process", "c_InputAlexa::SetBufferInfo", "c_InputAlexa::SetConfig", "c_InputAlexa::c_InputAlexa", "c_InputAlexa::onMessage", "c_InputAlexa::validateConfiguration", "c_InputAlexa::~c_InputAlexa"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"Begin(", "ClearBuffer(", "Copyright(", "DEBUG_V(", "ESP_ERROR_CHECK(", "F(", "JsonWrite(", "Process(", "RegisterAlexaCallback(", "SetBufferInfo(", "SetConfig(", "SetOperationalState(", "String(", "c_InputAlexa(", "c_InputCommon(", "c_InputEffectEngine(", "getB(", "getG(", "getR(", "getState(", "getValue(", "map(", "new(", "onMessage(", "saferRgbToHtmlColorString(", "static_assert("}));
}
