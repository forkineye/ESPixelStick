#include "output_test.hpp"
void testOutputUCS1903Rmt(){const auto h=readOutputProjectFile("include/output/OutputUCS1903Rmt.hpp"); const auto s=readOutputProjectFile("src/output/OutputUCS1903Rmt.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputUCS1903Rmt","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputUCS1903Rmt::c_OutputUCS1903Rmt","c_OutputUCS1903Rmt::~c_OutputUCS1903Rmt","c_OutputUCS1903Rmt::Begin","c_OutputUCS1903Rmt::SetConfig","c_OutputUCS1903Rmt::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputUCS1903Rmt);return UNITY_END();}

void test_OutputUCS1903Rmt_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS1903Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputUCS1903::Begin", "c_OutputUCS1903::GetStatus", "c_OutputUCS1903::PauseOutput", "c_OutputUCS1903::SetConfig", "c_OutputUCS1903::SetOutputBufferSize", "c_OutputUCS1903Rmt::Begin", "c_OutputUCS1903Rmt::GetStatus", "c_OutputUCS1903Rmt::ISR_GetNextBitToSend", "c_OutputUCS1903Rmt::PauseOutput", "c_OutputUCS1903Rmt::Poll", "c_OutputUCS1903Rmt::RmtPoll", "c_OutputUCS1903Rmt::SetConfig", "c_OutputUCS1903Rmt::SetOutputBufferSize", "c_OutputUCS1903Rmt::StartNewDataFrame", "c_OutputUCS1903Rmt::c_OutputUCS1903Rmt", "c_OutputUCS1903Rmt::~c_OutputUCS1903Rmt"}));
}

void test_OutputUCS1903Rmt_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS1903Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputUCS1903::Begin", "c_OutputUCS1903::GetStatus", "c_OutputUCS1903::PauseOutput", "c_OutputUCS1903::SetConfig", "c_OutputUCS1903::SetOutputBufferSize", "c_OutputUCS1903Rmt::Begin", "c_OutputUCS1903Rmt::GetStatus", "c_OutputUCS1903Rmt::ISR_GetNextBitToSend", "c_OutputUCS1903Rmt::PauseOutput", "c_OutputUCS1903Rmt::Poll", "c_OutputUCS1903Rmt::RmtPoll", "c_OutputUCS1903Rmt::SetConfig", "c_OutputUCS1903Rmt::SetOutputBufferSize", "c_OutputUCS1903Rmt::StartNewDataFrame", "c_OutputUCS1903Rmt::c_OutputUCS1903Rmt", "c_OutputUCS1903Rmt::~c_OutputUCS1903Rmt"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetStatus(", "INC_UCS1903_RMT_DEBUG_COUNTERS(", "ISR_GetBufferAddress(", "ISR_GetNextBitToSend(", "ISR_GetNextBitToSendBase(", "ISR_StartNewFrame(", "JsonWrite(", "PauseOutput(", "SetBitDuration(", "StartNewDataFrame(", "StartNewDataFrameBase(", "StartNewFrame(", "String(", "c_OutputUCS1903(", "c_OutputUCS1903Rmt(", "canRefresh(", "defined(", "gpio_num_t(", "uint32_t("}));
}
