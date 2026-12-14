#include "output_test.hpp"
void testOutputGECERmt(){const auto h=readOutputProjectFile("include/output/OutputGECERmt.hpp"); const auto s=readOutputProjectFile("src/output/OutputGECERmt.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputGECERmt","Begin","SetConfig","GetConfig"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputGECERmt::c_OutputGECERmt","c_OutputGECERmt::~c_OutputGECERmt","c_OutputGECERmt::Begin","c_OutputGECERmt::SetConfig","c_OutputGECERmt::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputGECERmt);return UNITY_END();}

void test_OutputGECERmt_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGECERmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGECE::Begin", "c_OutputGECE::GetStatus", "c_OutputGECE::PauseOutput", "c_OutputGECE::SetConfig", "c_OutputGECE::SetOutputBufferSize", "c_OutputGECERmt::Begin", "c_OutputGECERmt::GetStatus", "c_OutputGECERmt::ISR_GetNextBitToSend", "c_OutputGECERmt::ISR_StartNewDataFrame", "c_OutputGECERmt::PauseOutput", "c_OutputGECERmt::Poll", "c_OutputGECERmt::RmtPoll", "c_OutputGECERmt::SetConfig", "c_OutputGECERmt::SetOutputBufferSize", "c_OutputGECERmt::c_OutputGECERmt", "c_OutputGECERmt::~c_OutputGECERmt", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend"}));
}

void test_OutputGECERmt_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGECERmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGECE::Begin", "c_OutputGECE::GetStatus", "c_OutputGECE::PauseOutput", "c_OutputGECE::SetConfig", "c_OutputGECE::SetOutputBufferSize", "c_OutputGECERmt::Begin", "c_OutputGECERmt::GetStatus", "c_OutputGECERmt::ISR_GetNextBitToSend", "c_OutputGECERmt::ISR_StartNewDataFrame", "c_OutputGECERmt::PauseOutput", "c_OutputGECERmt::Poll", "c_OutputGECERmt::RmtPoll", "c_OutputGECERmt::SetConfig", "c_OutputGECERmt::SetOutputBufferSize", "c_OutputGECERmt::c_OutputGECERmt", "c_OutputGECERmt::~c_OutputGECERmt", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetStatus(", "INC_GECE_RMT_DEBUG_COUNTERS(", "ISR_GetBufferAddress(", "ISR_GetNextBitToSend(", "ISR_GetNextBitToSendBase(", "ISR_StartNewDataFrame(", "ISR_StartNewFrame(", "JsonWrite(", "PauseOutput(", "StartNewDataFrameBase(", "StartNewFrame(", "String(", "c_OutputGECE(", "c_OutputGECERmt(", "canRefresh(", "defined(", "gpio_num_t(", "uint32_t("}));
}
