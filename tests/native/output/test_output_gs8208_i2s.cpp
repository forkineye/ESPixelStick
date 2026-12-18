#include "output_test.hpp"
void testOutputGS8208I2S(){const auto h=readOutputProjectFile("include/output/OutputGS8208I2S.hpp"); const auto s=readOutputProjectFile("src/output/OutputGS8208I2S.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputGS8208I2S","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputGS8208I2S::c_OutputGS8208I2S","c_OutputGS8208I2S::~c_OutputGS8208I2S","c_OutputGS8208I2S::Begin","c_OutputGS8208I2S::SetConfig","c_OutputGS8208I2S::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputGS8208I2S);return UNITY_END();}

void test_OutputGS8208I2S_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGS8208I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGS8208::Begin", "c_OutputGS8208::GetStatus", "c_OutputGS8208::ISR_StartNewFrame", "c_OutputGS8208::PauseOutput", "c_OutputGS8208::SetConfig", "c_OutputGS8208::SetOutputBufferSize", "c_OutputGS8208I2S::Begin", "c_OutputGS8208I2S::CalculateFrameBitSlices", "c_OutputGS8208I2S::GetStatus", "c_OutputGS8208I2S::ISR_GetNextDataSlicesToSend", "c_OutputGS8208I2S::ISR_SetUpNextDataToSend", "c_OutputGS8208I2S::ISR_StartNewDataFrame", "c_OutputGS8208I2S::PauseOutput", "c_OutputGS8208I2S::SetConfig", "c_OutputGS8208I2S::SetDefaultDataValue", "c_OutputGS8208I2S::SetOutputBufferSize", "c_OutputGS8208I2S::c_OutputGS8208I2S", "c_OutputGS8208I2S::~c_OutputGS8208I2S", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend"}));
}

void test_OutputGS8208I2S_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGS8208I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGS8208::Begin", "c_OutputGS8208::GetStatus", "c_OutputGS8208::ISR_StartNewFrame", "c_OutputGS8208::PauseOutput", "c_OutputGS8208::SetConfig", "c_OutputGS8208::SetOutputBufferSize", "c_OutputGS8208I2S::Begin", "c_OutputGS8208I2S::CalculateFrameBitSlices", "c_OutputGS8208I2S::GetStatus", "c_OutputGS8208I2S::ISR_GetNextDataSlicesToSend", "c_OutputGS8208I2S::ISR_SetUpNextDataToSend", "c_OutputGS8208I2S::ISR_StartNewDataFrame", "c_OutputGS8208I2S::PauseOutput", "c_OutputGS8208I2S::SetConfig", "c_OutputGS8208I2S::SetDefaultDataValue", "c_OutputGS8208I2S::SetOutputBufferSize", "c_OutputGS8208I2S::c_OutputGS8208I2S", "c_OutputGS8208I2S::~c_OutputGS8208I2S", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"CalculateFrameBitSlices(", "Copyright(", "DEBUG_V(", "EnableOutput(", "F(", "GetDataSlicesToSendBase(", "GetI2sDriver(", "GetNumTimeSlicesForTargetTimeNS(", "INC_GS8208_I2S_DEBUG_COUNTER(", "ISR_GetNextDataSlicesToSend(", "ISR_SetUpNextDataToSend(", "ISR_StartNewDataFrame(", "IsPaused(", "JsonWrite(", "PauseOutput(", "RegisterSlotDevice(", "RemoveSlotDevice(", "SetDefaultDataValue(", "SetDefaultDataValueBase(", "SetGpio(", "StartNewFrameBase(", "String(", "c_OutputGS8208(", "c_OutputGS8208I2S(", "defined(", "gpio_num_t(", "memset(", "uint(", "uint32_t("}));
}
