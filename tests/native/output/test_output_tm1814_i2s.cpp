#include "output_test.hpp"
void testOutputTM1814I2S(){const auto h=readOutputProjectFile("include/output/OutputTM1814I2S.hpp"); const auto s=readOutputProjectFile("src/output/OutputTM1814I2S.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputTM1814I2S","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputTM1814I2S::c_OutputTM1814I2S","c_OutputTM1814I2S::~c_OutputTM1814I2S","c_OutputTM1814I2S::Begin","c_OutputTM1814I2S::SetConfig","c_OutputTM1814I2S::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputTM1814I2S);return UNITY_END();}

void test_OutputTM1814I2S_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTM1814I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputTM1814::Begin", "c_OutputTM1814::GetStatus", "c_OutputTM1814::ISR_StartNewFrame", "c_OutputTM1814::PauseOutput", "c_OutputTM1814::SetConfig", "c_OutputTM1814::SetOutputBufferSize", "c_OutputTM1814I2S::Begin", "c_OutputTM1814I2S::CalculateFrameBitSlices", "c_OutputTM1814I2S::GetStatus", "c_OutputTM1814I2S::ISR_GetNextDataSlicesToSend", "c_OutputTM1814I2S::ISR_SetUpNextDataToSend", "c_OutputTM1814I2S::ISR_StartNewDataFrame", "c_OutputTM1814I2S::PauseOutput", "c_OutputTM1814I2S::SetConfig", "c_OutputTM1814I2S::SetDefaultDataValue", "c_OutputTM1814I2S::SetOutputBufferSize", "c_OutputTM1814I2S::c_OutputTM1814I2S", "c_OutputTM1814I2S::~c_OutputTM1814I2S"}));
}

void test_OutputTM1814I2S_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTM1814I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputTM1814::Begin", "c_OutputTM1814::GetStatus", "c_OutputTM1814::ISR_StartNewFrame", "c_OutputTM1814::PauseOutput", "c_OutputTM1814::SetConfig", "c_OutputTM1814::SetOutputBufferSize", "c_OutputTM1814I2S::Begin", "c_OutputTM1814I2S::CalculateFrameBitSlices", "c_OutputTM1814I2S::GetStatus", "c_OutputTM1814I2S::ISR_GetNextDataSlicesToSend", "c_OutputTM1814I2S::ISR_SetUpNextDataToSend", "c_OutputTM1814I2S::ISR_StartNewDataFrame", "c_OutputTM1814I2S::PauseOutput", "c_OutputTM1814I2S::SetConfig", "c_OutputTM1814I2S::SetDefaultDataValue", "c_OutputTM1814I2S::SetOutputBufferSize", "c_OutputTM1814I2S::c_OutputTM1814I2S", "c_OutputTM1814I2S::~c_OutputTM1814I2S"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"CalculateFrameBitSlices(", "Copyright(", "DEBUG_V(", "EnableOutput(", "F(", "GetDataSlicesToSendBase(", "GetI2sDriver(", "GetNumTimeSlicesForTargetTimeNS(", "INC_TM1814_I2S_DEBUG_COUNTER(", "ISR_GetNextDataSlicesToSend(", "ISR_SetUpNextDataToSend(", "ISR_StartNewDataFrame(", "IsPaused(", "JsonWrite(", "PauseOutput(", "RegisterSlotDevice(", "RemoveSlotDevice(", "SetDefaultDataValue(", "SetDefaultDataValueBase(", "SetGpio(", "StartNewFrameBase(", "String(", "c_OutputTM1814(", "c_OutputTM1814I2S(", "defined(", "gpio_num_t(", "memset(", "uint(", "uint32_t("}));
}
