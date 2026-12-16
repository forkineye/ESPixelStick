#include "output_test.hpp"
void testOutputWS2811Rmt(){const auto h=readOutputProjectFile("include/output/OutputWS2811Rmt.hpp"); const auto s=readOutputProjectFile("src/output/OutputWS2811Rmt.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputWS2811Rmt","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputWS2811Rmt::c_OutputWS2811Rmt","c_OutputWS2811Rmt::~c_OutputWS2811Rmt","c_OutputWS2811Rmt::Begin","c_OutputWS2811Rmt::SetConfig","c_OutputWS2811Rmt::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputWS2811Rmt);return UNITY_END();}

void test_OutputWS2811Rmt_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2811Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputWS2811::Begin", "c_OutputWS2811::GetStatus", "c_OutputWS2811::PauseOutput", "c_OutputWS2811::SetConfig", "c_OutputWS2811::SetOutputBufferSize", "c_OutputWS2811Rmt::Begin", "c_OutputWS2811Rmt::GetStatus", "c_OutputWS2811Rmt::ISR_GetNextBitToSend", "c_OutputWS2811Rmt::PauseOutput", "c_OutputWS2811Rmt::Poll", "c_OutputWS2811Rmt::RmtPoll", "c_OutputWS2811Rmt::SetConfig", "c_OutputWS2811Rmt::SetOutputBufferSize", "c_OutputWS2811Rmt::StartNewDataFrame", "c_OutputWS2811Rmt::c_OutputWS2811Rmt", "c_OutputWS2811Rmt::~c_OutputWS2811Rmt"}));
}

void test_OutputWS2811Rmt_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2811Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputWS2811::Begin", "c_OutputWS2811::GetStatus", "c_OutputWS2811::PauseOutput", "c_OutputWS2811::SetConfig", "c_OutputWS2811::SetOutputBufferSize", "c_OutputWS2811Rmt::Begin", "c_OutputWS2811Rmt::GetStatus", "c_OutputWS2811Rmt::ISR_GetNextBitToSend", "c_OutputWS2811Rmt::PauseOutput", "c_OutputWS2811Rmt::Poll", "c_OutputWS2811Rmt::RmtPoll", "c_OutputWS2811Rmt::SetConfig", "c_OutputWS2811Rmt::SetOutputBufferSize", "c_OutputWS2811Rmt::StartNewDataFrame", "c_OutputWS2811Rmt::c_OutputWS2811Rmt", "c_OutputWS2811Rmt::~c_OutputWS2811Rmt"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "F(", "GetFrameStartTimeInMicroSec(", "GetStatus(", "INC_WS2811_RMT_DEBUG_COUNTERS(", "ISR_GetBufferAddress(", "ISR_GetNextBitToSend(", "ISR_GetNextBitToSendBase(", "ISR_StartNewFrame(", "JsonWrite(", "PauseOutput(", "SetBitDuration(", "StartNewDataFrame(", "StartNewDataFrameBase(", "StartNewFrame(", "String(", "c_OutputWS2811(", "c_OutputWS2811Rmt(", "canRefresh(", "defined(", "gpio_num_t(", "micros(", "uint32_t("}));
}
