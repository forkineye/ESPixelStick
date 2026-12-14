#include "output_test.hpp"
void testOutputRelay(){const auto h=readOutputProjectFile("include/output/OutputRelay.hpp"); const auto s=readOutputProjectFile("src/output/OutputRelay.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputRelay","SetConfig","GetConfig","Process","GetDriverName","RelayUpdate"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputRelay::c_OutputRelay","c_OutputRelay::~c_OutputRelay","c_OutputRelay::SetConfig","c_OutputRelay::GetConfig","c_OutputRelay::Process","c_OutputRelay::RelayUpdate","c_OutputRelay::GetDriverName"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputRelay);return UNITY_END();}

void test_OutputRelay_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputRelay.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputRelay::Begin", "c_OutputRelay::GetConfig", "c_OutputRelay::GetDriverName", "c_OutputRelay::GetStatus", "c_OutputRelay::OutputValue", "c_OutputRelay::Poll", "c_OutputRelay::RelayUpdate", "c_OutputRelay::SetConfig", "c_OutputRelay::ValidateGpio", "c_OutputRelay::c_OutputRelay", "c_OutputRelay::validate", "c_OutputRelay::~c_OutputRelay"}));
}

void test_OutputRelay_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputRelay.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputRelay::Begin", "c_OutputRelay::GetConfig", "c_OutputRelay::GetDriverName", "c_OutputRelay::GetStatus", "c_OutputRelay::OutputValue", "c_OutputRelay::Poll", "c_OutputRelay::RelayUpdate", "c_OutputRelay::SetConfig", "c_OutputRelay::ValidateGpio", "c_OutputRelay::c_OutputRelay", "c_OutputRelay::validate", "c_OutputRelay::~c_OutputRelay"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"DEBUGV(", "DEBUG_V(", "ESP_IDF_VERSION_VAL(", "F(", "GetConfig(", "GetOutputPortId(", "ISR_ReportNewFrame(", "JsonWrite(", "OutputValue(", "PrettyPrint(", "ResetGpio(", "SetOutputBufferSize(", "String(", "analogWrite(", "c_OutputCommon(", "c_OutputRelay(", "defined(", "digitalWrite(", "equalsIgnoreCase(", "gpio_num_t(", "int(", "ledcAttach(", "ledcAttachPin(", "ledcSetup(", "ledcWrite(", "logcon(", "map(", "or(", "pinMode(", "pixel(", "setFromJSON(", "toInt(", "uint8_t(", "validate("}));
}
