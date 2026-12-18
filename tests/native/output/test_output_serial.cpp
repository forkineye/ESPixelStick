#include "output_test.hpp"
void testOutputSerial(){const auto h=readOutputProjectFile("include/output/OutputSerial.hpp"); const auto s=readOutputProjectFile("src/output/OutputSerial.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputSerial","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputSerial::c_OutputSerial","c_OutputSerial::~c_OutputSerial","c_OutputSerial::SetConfig","c_OutputSerial::GetConfig","c_OutputSerial::Process","c_OutputSerial::GetDriverName"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputSerial);return UNITY_END();}

void test_OutputSerial_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSerial.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputCommon::GetBufferAddress", "c_OutputCommon::GetBufferUsedSize", "c_OutputCommon::GetConfig", "c_OutputCommon::SetConfig", "c_OutputCommon::SetOutputBufferSize", "c_OutputSerial::Begin", "c_OutputSerial::GetConfig", "c_OutputSerial::GetDriverName", "c_OutputSerial::GetStatus", "c_OutputSerial::ISR_GetNextIntensityToSend", "c_OutputSerial::ISR_StartNewFrame", "c_OutputSerial::SetConfig", "c_OutputSerial::SetFrameDurration", "c_OutputSerial::SetOutputBufferSize", "c_OutputSerial::c_OutputSerial", "c_OutputSerial::validate", "c_OutputSerial::~c_OutputSerial"}));
}

void test_OutputSerial_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSerial.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputCommon::GetBufferAddress", "c_OutputCommon::GetBufferUsedSize", "c_OutputCommon::GetConfig", "c_OutputCommon::SetConfig", "c_OutputCommon::SetOutputBufferSize", "c_OutputSerial::Begin", "c_OutputSerial::GetConfig", "c_OutputSerial::GetDriverName", "c_OutputSerial::GetStatus", "c_OutputSerial::ISR_GetNextIntensityToSend", "c_OutputSerial::ISR_StartNewFrame", "c_OutputSerial::SetConfig", "c_OutputSerial::SetFrameDurration", "c_OutputSerial::SetOutputBufferSize", "c_OutputSerial::c_OutputSerial", "c_OutputSerial::validate", "c_OutputSerial::~c_OutputSerial"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "F(", "GetConfig(", "ISR_GetBufferAddress(", "ISR_MoreDataToSend(", "ISR_ReportNewFrame(", "JsonWrite(", "SERIAL_DEBUG_COUNTER(", "SetFrameDurration(", "SetOutputBufferSize(", "String(", "c_OutputCommon(", "c_OutputSerial(", "defined(", "float(", "int(", "logcon(", "memset(", "setFromJSON(", "strlen(", "uint32_t(", "uint8_t(", "validate("}));
}
