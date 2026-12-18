#include "output_test.hpp"
void testOutputTM1814Rmt(){const auto h=readOutputProjectFile("include/output/OutputTM1814Rmt.hpp"); const auto s=readOutputProjectFile("src/output/OutputTM1814Rmt.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputTM1814Rmt","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputTM1814Rmt::c_OutputTM1814Rmt","c_OutputTM1814Rmt::~c_OutputTM1814Rmt","c_OutputTM1814Rmt::Begin","c_OutputTM1814Rmt::SetConfig","c_OutputTM1814Rmt::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputTM1814Rmt);return UNITY_END();}

void test_OutputTM1814Rmt_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTM1814Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputTM1814::Begin", "c_OutputTM1814::GetStatus", "c_OutputTM1814::PauseOutput", "c_OutputTM1814::SetConfig", "c_OutputTM1814::SetOutputBufferSize", "c_OutputTM1814Rmt::Begin", "c_OutputTM1814Rmt::GetStatus", "c_OutputTM1814Rmt::ISR_GetNextBitToSend", "c_OutputTM1814Rmt::ISR_StartNewDataFrame", "c_OutputTM1814Rmt::PauseOutput", "c_OutputTM1814Rmt::Poll", "c_OutputTM1814Rmt::RmtPoll", "c_OutputTM1814Rmt::SetConfig", "c_OutputTM1814Rmt::SetOutputBufferSize", "c_OutputTM1814Rmt::c_OutputTM1814Rmt", "c_OutputTM1814Rmt::~c_OutputTM1814Rmt"}));
}

void test_OutputTM1814Rmt_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTM1814Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputTM1814::Begin", "c_OutputTM1814::GetStatus", "c_OutputTM1814::PauseOutput", "c_OutputTM1814::SetConfig", "c_OutputTM1814::SetOutputBufferSize", "c_OutputTM1814Rmt::Begin", "c_OutputTM1814Rmt::GetStatus", "c_OutputTM1814Rmt::ISR_GetNextBitToSend", "c_OutputTM1814Rmt::ISR_StartNewDataFrame", "c_OutputTM1814Rmt::PauseOutput", "c_OutputTM1814Rmt::Poll", "c_OutputTM1814Rmt::RmtPoll", "c_OutputTM1814Rmt::SetConfig", "c_OutputTM1814Rmt::SetOutputBufferSize", "c_OutputTM1814Rmt::c_OutputTM1814Rmt", "c_OutputTM1814Rmt::~c_OutputTM1814Rmt"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "INC_TM1814_RMT_DEBUG_COUNTERS(", "ISR_GetBufferAddress(", "ISR_GetNextBitToSend(", "ISR_GetNextBitToSendBase(", "ISR_StartNewDataFrame(", "ISR_StartNewFrame(", "JsonWrite(", "PauseOutput(", "SetBitDuration(", "StartNewDataFrameBase(", "StartNewFrame(", "String(", "c_OutputTM1814(", "c_OutputTM1814Rmt(", "canRefresh(", "defined(", "gpio_num_t(", "uint32_t("}));
}
