#include "output_test.hpp"
void testOutputGS8208Rmt(){const auto h=readOutputProjectFile("include/output/OutputGS8208Rmt.hpp"); const auto s=readOutputProjectFile("src/output/OutputGS8208Rmt.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputGS8208Rmt","Begin","SetConfig","GetConfig"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputGS8208Rmt::c_OutputGS8208Rmt","c_OutputGS8208Rmt::~c_OutputGS8208Rmt","c_OutputGS8208Rmt::Begin","c_OutputGS8208Rmt::SetConfig","c_OutputGS8208Rmt::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputGS8208Rmt);return UNITY_END();}

void test_OutputGS8208Rmt_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGS8208Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGS8208::Begin", "c_OutputGS8208::GetStatus", "c_OutputGS8208::PauseOutput", "c_OutputGS8208::SetConfig", "c_OutputGS8208::SetOutputBufferSize", "c_OutputGS8208Rmt::Begin", "c_OutputGS8208Rmt::GetStatus", "c_OutputGS8208Rmt::ISR_GetNextBitToSend", "c_OutputGS8208Rmt::ISR_StartNewDataFrame", "c_OutputGS8208Rmt::PauseOutput", "c_OutputGS8208Rmt::Poll", "c_OutputGS8208Rmt::RmtPoll", "c_OutputGS8208Rmt::SetConfig", "c_OutputGS8208Rmt::SetOutputBufferSize", "c_OutputGS8208Rmt::c_OutputGS8208Rmt", "c_OutputGS8208Rmt::~c_OutputGS8208Rmt", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend"}));
}

void test_OutputGS8208Rmt_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGS8208Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGS8208::Begin", "c_OutputGS8208::GetStatus", "c_OutputGS8208::PauseOutput", "c_OutputGS8208::SetConfig", "c_OutputGS8208::SetOutputBufferSize", "c_OutputGS8208Rmt::Begin", "c_OutputGS8208Rmt::GetStatus", "c_OutputGS8208Rmt::ISR_GetNextBitToSend", "c_OutputGS8208Rmt::ISR_StartNewDataFrame", "c_OutputGS8208Rmt::PauseOutput", "c_OutputGS8208Rmt::Poll", "c_OutputGS8208Rmt::RmtPoll", "c_OutputGS8208Rmt::SetConfig", "c_OutputGS8208Rmt::SetOutputBufferSize", "c_OutputGS8208Rmt::c_OutputGS8208Rmt", "c_OutputGS8208Rmt::~c_OutputGS8208Rmt", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetStatus(", "INC_GS8208_RMT_DEBUG_COUNTERS(", "ISR_GetBufferAddress(", "ISR_GetNextBitToSend(", "ISR_GetNextBitToSendBase(", "ISR_StartNewDataFrame(", "ISR_StartNewFrame(", "JsonWrite(", "PauseOutput(", "SetBitDuration(", "StartNewDataFrameBase(", "StartNewFrame(", "String(", "c_OutputGS8208(", "c_OutputGS8208Rmt(", "canRefresh(", "defined(", "gpio_num_t(", "uint32_t("}));
}
