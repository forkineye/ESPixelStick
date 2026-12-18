#include "output_test.hpp"
void testOutputGrinch(){const auto h=readOutputProjectFile("include/output/OutputGrinch.hpp"); const auto s=readOutputProjectFile("src/output/OutputGrinch.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputGrinch","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputGrinch::c_OutputGrinch","c_OutputGrinch::~c_OutputGrinch","c_OutputGrinch::SetConfig","c_OutputGrinch::GetConfig","c_OutputGrinch::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputGrinch);return UNITY_END();}

void test_OutputGrinch_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGrinch.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputCommon::GetConfig", "c_OutputCommon::SetConfig", "c_OutputCommon::SetOutputBufferSize", "c_OutputGrinch::GetConfig", "c_OutputGrinch::GetStatus", "c_OutputGrinch::ISR_GetNextIntensityToSend", "c_OutputGrinch::SetConfig", "c_OutputGrinch::SetOutputBufferSize", "c_OutputGrinch::StartNewFrame", "c_OutputGrinch::c_OutputGrinch", "c_OutputGrinch::~c_OutputGrinch"}));
}

void test_OutputGrinch_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGrinch.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputCommon::GetConfig", "c_OutputCommon::SetConfig", "c_OutputCommon::SetOutputBufferSize", "c_OutputGrinch::GetConfig", "c_OutputGrinch::GetStatus", "c_OutputGrinch::ISR_GetNextIntensityToSend", "c_OutputGrinch::SetConfig", "c_OutputGrinch::SetOutputBufferSize", "c_OutputGrinch::StartNewFrame", "c_OutputGrinch::c_OutputGrinch", "c_OutputGrinch::~c_OutputGrinch"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "GetNumOutputBufferBytesNeeded(", "ISR_GetBufferAddress(", "ISR_MoreDataToSend(", "ISR_ReportNewFrame(", "JsonWrite(", "ON(", "SetFrameDurration(", "SetOutputBufferSize(", "String(", "c_OutputCommon(", "c_OutputGrinch(", "float(", "memset(", "setFromJSON(", "uint8_t("}));
}
