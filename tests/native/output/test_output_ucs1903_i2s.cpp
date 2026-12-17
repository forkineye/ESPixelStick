#include "output_test.hpp"
void testOutputUCS1903I2S(){const auto h=readOutputProjectFile("include/output/OutputUCS1903I2S.hpp"); const auto s=readOutputProjectFile("src/output/OutputUCS1903I2S.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputUCS1903I2S","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputUCS1903I2S::c_OutputUCS1903I2S","c_OutputUCS1903I2S::~c_OutputUCS1903I2S","c_OutputUCS1903I2S::Begin","c_OutputUCS1903I2S::SetConfig","c_OutputUCS1903I2S::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputUCS1903I2S);return UNITY_END();}

void test_OutputUCS1903I2S_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS1903I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputUCS1903::Begin", "c_OutputUCS1903::GetStatus", "c_OutputUCS1903::ISR_StartNewFrame", "c_OutputUCS1903::PauseOutput", "c_OutputUCS1903::SetConfig", "c_OutputUCS1903::SetOutputBufferSize", "c_OutputUCS1903I2S::Begin", "c_OutputUCS1903I2S::CalculateFrameBitSlices", "c_OutputUCS1903I2S::GetStatus", "c_OutputUCS1903I2S::ISR_GetNextDataSlicesToSend", "c_OutputUCS1903I2S::ISR_SetUpNextDataToSend", "c_OutputUCS1903I2S::ISR_StartNewDataFrame", "c_OutputUCS1903I2S::PauseOutput", "c_OutputUCS1903I2S::SetConfig", "c_OutputUCS1903I2S::SetDefaultDataValue", "c_OutputUCS1903I2S::SetOutputBufferSize", "c_OutputUCS1903I2S::c_OutputUCS1903I2S", "c_OutputUCS1903I2S::~c_OutputUCS1903I2S"}));
}

void test_OutputUCS1903I2S_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS1903I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputUCS1903::Begin", "c_OutputUCS1903::GetStatus", "c_OutputUCS1903::ISR_StartNewFrame", "c_OutputUCS1903::PauseOutput", "c_OutputUCS1903::SetConfig", "c_OutputUCS1903::SetOutputBufferSize", "c_OutputUCS1903I2S::Begin", "c_OutputUCS1903I2S::CalculateFrameBitSlices", "c_OutputUCS1903I2S::GetStatus", "c_OutputUCS1903I2S::ISR_GetNextDataSlicesToSend", "c_OutputUCS1903I2S::ISR_SetUpNextDataToSend", "c_OutputUCS1903I2S::ISR_StartNewDataFrame", "c_OutputUCS1903I2S::PauseOutput", "c_OutputUCS1903I2S::SetConfig", "c_OutputUCS1903I2S::SetDefaultDataValue", "c_OutputUCS1903I2S::SetOutputBufferSize", "c_OutputUCS1903I2S::c_OutputUCS1903I2S", "c_OutputUCS1903I2S::~c_OutputUCS1903I2S"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"CalculateFrameBitSlices(", "Copyright(", "DEBUG_V(", "EnableOutput(", "F(", "GetDataSlicesToSendBase(", "GetI2sDriver(", "GetNumTimeSlicesForTargetTimeNS(", "INC_UCS1903_I2S_DEBUG_COUNTER(", "ISR_GetNextDataSlicesToSend(", "ISR_SetUpNextDataToSend(", "ISR_StartNewDataFrame(", "IsPaused(", "JsonWrite(", "PauseOutput(", "RegisterSlotDevice(", "RemoveSlotDevice(", "SetDefaultDataValue(", "SetDefaultDataValueBase(", "SetGpio(", "StartNewFrameBase(", "String(", "c_OutputUCS1903(", "c_OutputUCS1903I2S(", "defined(", "gpio_num_t(", "memset(", "uint(", "uint32_t("}));
}
