#include "output_test.hpp"
void testOutputWS2811I2S(){const auto h=readOutputProjectFile("include/output/OutputWS2811I2S.hpp"); const auto s=readOutputProjectFile("src/output/OutputWS2811I2S.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputWS2811I2S","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputWS2811I2S::c_OutputWS2811I2S","c_OutputWS2811I2S::~c_OutputWS2811I2S","c_OutputWS2811I2S::Begin","c_OutputWS2811I2S::SetConfig","c_OutputWS2811I2S::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputWS2811I2S);return UNITY_END();}

void test_OutputWS2811I2S_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2811I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputWS2811::Begin", "c_OutputWS2811::GetStatus", "c_OutputWS2811::ISR_StartNewFrame", "c_OutputWS2811::PauseOutput", "c_OutputWS2811::SetConfig", "c_OutputWS2811::SetOutputBufferSize", "c_OutputWS2811I2S::Begin", "c_OutputWS2811I2S::CalculateFrameBitSlices", "c_OutputWS2811I2S::GetStatus", "c_OutputWS2811I2S::ISR_GetNextDataSlicesToSend", "c_OutputWS2811I2S::ISR_SetUpNextDataToSend", "c_OutputWS2811I2S::ISR_StartNewDataFrame", "c_OutputWS2811I2S::PauseOutput", "c_OutputWS2811I2S::SetConfig", "c_OutputWS2811I2S::SetDefaultDataValue", "c_OutputWS2811I2S::SetOutputBufferSize", "c_OutputWS2811I2S::c_OutputWS2811I2S", "c_OutputWS2811I2S::~c_OutputWS2811I2S"}));
}

void test_OutputWS2811I2S_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2811I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputWS2811::Begin", "c_OutputWS2811::GetStatus", "c_OutputWS2811::ISR_StartNewFrame", "c_OutputWS2811::PauseOutput", "c_OutputWS2811::SetConfig", "c_OutputWS2811::SetOutputBufferSize", "c_OutputWS2811I2S::Begin", "c_OutputWS2811I2S::CalculateFrameBitSlices", "c_OutputWS2811I2S::GetStatus", "c_OutputWS2811I2S::ISR_GetNextDataSlicesToSend", "c_OutputWS2811I2S::ISR_SetUpNextDataToSend", "c_OutputWS2811I2S::ISR_StartNewDataFrame", "c_OutputWS2811I2S::PauseOutput", "c_OutputWS2811I2S::SetConfig", "c_OutputWS2811I2S::SetDefaultDataValue", "c_OutputWS2811I2S::SetOutputBufferSize", "c_OutputWS2811I2S::c_OutputWS2811I2S", "c_OutputWS2811I2S::~c_OutputWS2811I2S"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"CalculateFrameBitSlices(", "Copyright(", "DEBUG_V(", "EnableOutput(", "F(", "GetDataSlicesToSendBase(", "GetI2sDriver(", "GetNumTimeSlicesForTargetTimeNS(", "INC_WS2811_I2S_DEBUG_COUNTER(", "ISR_GetNextDataSlicesToSend(", "ISR_SetUpNextDataToSend(", "ISR_StartNewDataFrame(", "IsPaused(", "JsonWrite(", "PauseOutput(", "RegisterSlotDevice(", "RemoveSlotDevice(", "SetDefaultDataValue(", "SetDefaultDataValueBase(", "SetGpio(", "StartNewFrameBase(", "String(", "c_OutputWS2811(", "c_OutputWS2811I2S(", "defined(", "gpio_num_t(", "memset(", "state(", "uint(", "uint32_t("}));
}
