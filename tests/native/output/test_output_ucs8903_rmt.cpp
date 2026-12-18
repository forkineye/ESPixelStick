#include "output_test.hpp"
void testOutputUCS8903Rmt(){const auto h=readOutputProjectFile("include/output/OutputUCS8903Rmt.hpp"); const auto s=readOutputProjectFile("src/output/OutputUCS8903Rmt.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputUCS8903Rmt","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputUCS8903Rmt::c_OutputUCS8903Rmt","c_OutputUCS8903Rmt::~c_OutputUCS8903Rmt","c_OutputUCS8903Rmt::Begin","c_OutputUCS8903Rmt::SetConfig","c_OutputUCS8903Rmt::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputUCS8903Rmt);return UNITY_END();}

void test_OutputUCS8903Rmt_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS8903Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputUCS8903::Begin", "c_OutputUCS8903::GetStatus", "c_OutputUCS8903::PauseOutput", "c_OutputUCS8903::SetConfig", "c_OutputUCS8903::SetOutputBufferSize", "c_OutputUCS8903Rmt::Begin", "c_OutputUCS8903Rmt::GetStatus", "c_OutputUCS8903Rmt::ISR_GetNextBitToSend", "c_OutputUCS8903Rmt::ISR_StartNewDataFrame", "c_OutputUCS8903Rmt::PauseOutput", "c_OutputUCS8903Rmt::Poll", "c_OutputUCS8903Rmt::RmtPoll", "c_OutputUCS8903Rmt::SetConfig", "c_OutputUCS8903Rmt::SetOutputBufferSize", "c_OutputUCS8903Rmt::c_OutputUCS8903Rmt", "c_OutputUCS8903Rmt::~c_OutputUCS8903Rmt"}));
}

void test_OutputUCS8903Rmt_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS8903Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputUCS8903::Begin", "c_OutputUCS8903::GetStatus", "c_OutputUCS8903::PauseOutput", "c_OutputUCS8903::SetConfig", "c_OutputUCS8903::SetOutputBufferSize", "c_OutputUCS8903Rmt::Begin", "c_OutputUCS8903Rmt::GetStatus", "c_OutputUCS8903Rmt::ISR_GetNextBitToSend", "c_OutputUCS8903Rmt::ISR_StartNewDataFrame", "c_OutputUCS8903Rmt::PauseOutput", "c_OutputUCS8903Rmt::Poll", "c_OutputUCS8903Rmt::RmtPoll", "c_OutputUCS8903Rmt::SetConfig", "c_OutputUCS8903Rmt::SetOutputBufferSize", "c_OutputUCS8903Rmt::c_OutputUCS8903Rmt", "c_OutputUCS8903Rmt::~c_OutputUCS8903Rmt"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetStatus(", "INC_UCS8903_RMT_DEBUG_COUNTERS(", "ISR_GetBufferAddress(", "ISR_GetNextBitToSend(", "ISR_GetNextBitToSendBase(", "ISR_StartNewDataFrame(", "ISR_StartNewFrame(", "JsonWrite(", "PauseOutput(", "SetBitDuration(", "StartNewDataFrameBase(", "StartNewFrame(", "String(", "c_OutputUCS8903(", "c_OutputUCS8903Rmt(", "canRefresh(", "defined(", "gpio_num_t(", "uint32_t("}));
}
