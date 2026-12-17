#include "output_test.hpp"
void testOutputSerialRmt(){const auto h=readOutputProjectFile("include/output/OutputSerialRmt.hpp"); const auto s=readOutputProjectFile("src/output/OutputSerialRmt.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputSerialRmt","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputSerialRmt::c_OutputSerialRmt","c_OutputSerialRmt::~c_OutputSerialRmt","c_OutputSerialRmt::Begin","c_OutputSerialRmt::SetConfig","c_OutputSerialRmt::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputSerialRmt);return UNITY_END();}

void test_OutputSerialRmt_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSerialRmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputSerial::Begin", "c_OutputSerial::GetStatus", "c_OutputSerial::ISR_GetNextIntensityToSend", "c_OutputSerial::ISR_MoreDataToSend", "c_OutputSerial::PauseOutput", "c_OutputSerial::SetConfig", "c_OutputSerial::SetOutputBufferSize", "c_OutputSerialRmt::Begin", "c_OutputSerialRmt::GetStatus", "c_OutputSerialRmt::ISR_GetNextBitToSend", "c_OutputSerialRmt::ISR_StartNewDataFrame", "c_OutputSerialRmt::PauseOutput", "c_OutputSerialRmt::Poll", "c_OutputSerialRmt::RmtPoll", "c_OutputSerialRmt::SetConfig", "c_OutputSerialRmt::SetOutputBufferSize", "c_OutputSerialRmt::SetUpRmtBitTimes", "c_OutputSerialRmt::c_OutputSerialRmt", "c_OutputSerialRmt::~c_OutputSerialRmt"}));
}

void test_OutputSerialRmt_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSerialRmt.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputSerial::Begin", "c_OutputSerial::GetStatus", "c_OutputSerial::ISR_GetNextIntensityToSend", "c_OutputSerial::ISR_MoreDataToSend", "c_OutputSerial::PauseOutput", "c_OutputSerial::SetConfig", "c_OutputSerial::SetOutputBufferSize", "c_OutputSerialRmt::Begin", "c_OutputSerialRmt::GetStatus", "c_OutputSerialRmt::ISR_GetNextBitToSend", "c_OutputSerialRmt::ISR_StartNewDataFrame", "c_OutputSerialRmt::PauseOutput", "c_OutputSerialRmt::Poll", "c_OutputSerialRmt::RmtPoll", "c_OutputSerialRmt::SetConfig", "c_OutputSerialRmt::SetOutputBufferSize", "c_OutputSerialRmt::SetUpRmtBitTimes", "c_OutputSerialRmt::c_OutputSerialRmt", "c_OutputSerialRmt::~c_OutputSerialRmt"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetStatus(", "INC_SERIAL_RMT_DEBUG_COUNTERS(", "ISR_GetBufferAddress(", "ISR_GetNextBitToSend(", "ISR_GetNextBitToSendBase(", "ISR_StartNewDataFrame(", "ISR_StartNewFrame(", "JsonWrite(", "PauseOutput(", "SetBitDuration(", "SetUpRmtBitTimes(", "StartNewDataFrameBase(", "StartNewFrame(", "String(", "c_OutputSerial(", "c_OutputSerialRmt(", "canRefresh(", "defined(", "float(", "gpio_num_t(", "uint32_t("}));
}
