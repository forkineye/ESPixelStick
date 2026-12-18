#include "output_test.hpp"
void testOutputSerialI2S(){const auto h=readOutputProjectFile("include/output/OutputSerialI2S.hpp"); const auto s=readOutputProjectFile("src/output/OutputSerialI2S.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputSerialI2S","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputSerialI2S::c_OutputSerialI2S","c_OutputSerialI2S::~c_OutputSerialI2S","c_OutputSerialI2S::Begin","c_OutputSerialI2S::SetConfig","c_OutputSerialI2S::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputSerialI2S);return UNITY_END();}

void test_OutputSerialI2S_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSerialI2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputSerial::Begin", "c_OutputSerial::GetStatus", "c_OutputSerial::ISR_GetNextIntensityToSend", "c_OutputSerial::ISR_MoreDataToSend", "c_OutputSerial::ISR_StartNewFrame", "c_OutputSerial::PauseOutput", "c_OutputSerial::SetConfig", "c_OutputSerial::SetOutputBufferSize", "c_OutputSerialI2S::Begin", "c_OutputSerialI2S::CalculateFrameBitSlices", "c_OutputSerialI2S::GetStatus", "c_OutputSerialI2S::ISR_GetNextDataSlicesToSend", "c_OutputSerialI2S::ISR_SetUpNextDataToSend", "c_OutputSerialI2S::ISR_StartNewDataFrame", "c_OutputSerialI2S::PauseOutput", "c_OutputSerialI2S::SetConfig", "c_OutputSerialI2S::SetDefaultDataValue", "c_OutputSerialI2S::SetOutputBufferSize", "c_OutputSerialI2S::c_OutputSerialI2S", "c_OutputSerialI2S::~c_OutputSerialI2S"}));
}

void test_OutputSerialI2S_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSerialI2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputSerial::Begin", "c_OutputSerial::GetStatus", "c_OutputSerial::ISR_GetNextIntensityToSend", "c_OutputSerial::ISR_MoreDataToSend", "c_OutputSerial::ISR_StartNewFrame", "c_OutputSerial::PauseOutput", "c_OutputSerial::SetConfig", "c_OutputSerial::SetOutputBufferSize", "c_OutputSerialI2S::Begin", "c_OutputSerialI2S::CalculateFrameBitSlices", "c_OutputSerialI2S::GetStatus", "c_OutputSerialI2S::ISR_GetNextDataSlicesToSend", "c_OutputSerialI2S::ISR_SetUpNextDataToSend", "c_OutputSerialI2S::ISR_StartNewDataFrame", "c_OutputSerialI2S::PauseOutput", "c_OutputSerialI2S::SetConfig", "c_OutputSerialI2S::SetDefaultDataValue", "c_OutputSerialI2S::SetOutputBufferSize", "c_OutputSerialI2S::c_OutputSerialI2S", "c_OutputSerialI2S::~c_OutputSerialI2S"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"CalculateFrameBitSlices(", "Copyright(", "DEBUG_V(", "EnableOutput(", "GetDataSlicesToSendBase(", "GetI2sDriver(", "GetNumTimeSlicesForTargetTimeNS(", "INC_SERIAL_I2S_DEBUG_COUNTERS(", "ISR_GetNextDataSlicesToSend(", "ISR_SetUpNextDataToSend(", "ISR_StartNewDataFrame(", "IsPaused(", "JsonWrite(", "PauseOutput(", "RegisterSlotDevice(", "RemoveSlotDevice(", "SetDefaultDataValue(", "SetDefaultDataValueBase(", "SetGpio(", "StartNewFrameBase(", "String(", "c_OutputSerial(", "c_OutputSerialI2S(", "defined(", "float(", "gpio_num_t(", "memset(", "uint32_t("}));
}
