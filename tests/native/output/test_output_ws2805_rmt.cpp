#include "output_test.hpp"

void testOutputWS2805Rmt()
{
    const auto h = readOutputProjectFile("include/output/OutputWS2805Rmt.hpp");
    const auto s = readOutputProjectFile("src/output/OutputWS2805Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(h, {"class c_OutputWS2805Rmt", "Begin", "SetConfig", "GetStatus", "ISR_GetNextBitToSend", "StartNewDataFrame", "RmtPoll"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(s, {"c_OutputWS2805Rmt::c_OutputWS2805Rmt", "c_OutputWS2805Rmt::~c_OutputWS2805Rmt", "c_OutputWS2805Rmt::Begin", "c_OutputWS2805Rmt::SetConfig", "c_OutputWS2805Rmt::GetStatus"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOutputWS2805Rmt);
    RUN_TEST(test_OutputWS2805Rmt_CompleteFunctionContract);
    RUN_TEST(test_OutputWS2805Rmt_EveryOperationContract);
    return UNITY_END();
}

void test_OutputWS2805Rmt_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2805Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputWS2805::Begin", "c_OutputWS2805::GetStatus", "c_OutputWS2805::PauseOutput", "c_OutputWS2805::SetConfig", "c_OutputWS2805::SetOutputBufferSize", "c_OutputWS2805Rmt::Begin", "c_OutputWS2805Rmt::GetStatus", "c_OutputWS2805Rmt::ISR_GetNextBitToSend", "c_OutputWS2805Rmt::PauseOutput", "c_OutputWS2805Rmt::Poll", "c_OutputWS2805Rmt::RmtPoll", "c_OutputWS2805Rmt::SetConfig", "c_OutputWS2805Rmt::SetOutputBufferSize", "c_OutputWS2805Rmt::StartNewDataFrame", "c_OutputWS2805Rmt::c_OutputWS2805Rmt", "c_OutputWS2805Rmt::~c_OutputWS2805Rmt"}));
}

void test_OutputWS2805Rmt_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2805Rmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputWS2805::Begin", "c_OutputWS2805::GetStatus", "c_OutputWS2805::PauseOutput", "c_OutputWS2805::SetConfig", "c_OutputWS2805::SetOutputBufferSize", "c_OutputWS2805Rmt::Begin", "c_OutputWS2805Rmt::GetStatus", "c_OutputWS2805Rmt::ISR_GetNextBitToSend", "c_OutputWS2805Rmt::PauseOutput", "c_OutputWS2805Rmt::Poll", "c_OutputWS2805Rmt::RmtPoll", "c_OutputWS2805Rmt::SetConfig", "c_OutputWS2805Rmt::SetOutputBufferSize", "c_OutputWS2805Rmt::StartNewDataFrame", "c_OutputWS2805Rmt::c_OutputWS2805Rmt", "c_OutputWS2805Rmt::~c_OutputWS2805Rmt"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "F(", "GetFrameStartTimeInMicroSec(", "GetStatus(", "INC_WS2805_RMT_DEBUG_COUNTERS(", "ISR_GetBufferAddress(", "ISR_GetNextBitToSend(", "ISR_GetNextBitToSendBase(", "ISR_StartNewFrame(", "JsonWrite(", "PauseOutput(", "SetBitDuration(", "StartNewDataFrame(", "StartNewDataFrameBase(", "StartNewFrame(", "String(", "c_OutputWS2805(", "c_OutputWS2805Rmt(", "canRefresh(", "defined(", "gpio_num_t(", "micros(", "uint32_t("}));
}
