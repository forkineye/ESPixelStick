#include "output_test.hpp"
void testOutputCommon(){const auto h=readOutputProjectFile("include/output/OutputCommon.hpp"); const auto s=readOutputProjectFile("src/output/OutputCommon.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputCommon","SetConfig","GetConfig","GetStatus","GetNumOutputBufferBytesNeeded","WriteChannelData","ReadChannelData","SetOutputBufferSize"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputCommon::c_OutputCommon","c_OutputCommon::~c_OutputCommon","c_OutputCommon::SetConfig","c_OutputCommon::GetConfig","c_OutputCommon::SetOutputBufferSize","c_OutputCommon::BaseGetStatus","c_OutputCommon::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputCommon);return UNITY_END();}

void test_OutputCommon_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputCommon.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputCommon::ClearStatistics", "c_OutputCommon::GetConfig", "c_OutputCommon::ISR_ReportNewFrame", "c_OutputCommon::ReadChannelData", "c_OutputCommon::SetConfig", "c_OutputCommon::ValidateGpio", "c_OutputCommon::WriteChannelData", "c_OutputCommon::c_OutputCommon", "c_OutputCommon::~c_OutputCommon"}));
}

void test_OutputCommon_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputCommon.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputCommon::ClearStatistics", "c_OutputCommon::GetConfig", "c_OutputCommon::ISR_ReportNewFrame", "c_OutputCommon::ReadChannelData", "c_OutputCommon::SetConfig", "c_OutputCommon::ValidateGpio", "c_OutputCommon::WriteChannelData", "c_OutputCommon::c_OutputCommon", "c_OutputCommon::~c_OutputCommon"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "F(", "ISR_GetBufferAddress(", "JsonWrite(", "String(", "c_OutputCommon(", "gpio_num_t(", "int(", "logcon(", "memcpy(", "micros(", "setFromJSON(", "uint(", "uint8_t("}));
}
