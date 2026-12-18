#include "output_test.hpp"

void testOutputWS2805I2S()
{
    const auto h = readOutputProjectFile("include/output/OutputWS2805I2S.hpp");
    const auto s = readOutputProjectFile("src/output/OutputWS2805I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(h, {"class c_OutputWS2805I2S", "Begin", "SetConfig", "GetStatus", "ISR_GetNextDataSlicesToSend", "ISR_StartNewDataFrame", "SetDefaultDataValue"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(s, {"c_OutputWS2805I2S::c_OutputWS2805I2S", "c_OutputWS2805I2S::~c_OutputWS2805I2S", "c_OutputWS2805I2S::Begin", "c_OutputWS2805I2S::SetConfig", "c_OutputWS2805I2S::GetStatus"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOutputWS2805I2S);
    RUN_TEST(test_OutputWS2805I2S_CompleteFunctionContract);
    RUN_TEST(test_OutputWS2805I2S_EveryOperationContract);
    return UNITY_END();
}

void test_OutputWS2805I2S_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2805I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputWS2805::Begin", "c_OutputWS2805::GetStatus", "c_OutputWS2805::ISR_StartNewFrame", "c_OutputWS2805::PauseOutput", "c_OutputWS2805::SetConfig", "c_OutputWS2805::SetOutputBufferSize", "c_OutputWS2805I2S::Begin", "c_OutputWS2805I2S::CalculateFrameBitSlices", "c_OutputWS2805I2S::GetStatus", "c_OutputWS2805I2S::ISR_GetNextDataSlicesToSend", "c_OutputWS2805I2S::ISR_SetUpNextDataToSend", "c_OutputWS2805I2S::ISR_StartNewDataFrame", "c_OutputWS2805I2S::PauseOutput", "c_OutputWS2805I2S::SetConfig", "c_OutputWS2805I2S::SetDefaultDataValue", "c_OutputWS2805I2S::SetOutputBufferSize", "c_OutputWS2805I2S::c_OutputWS2805I2S", "c_OutputWS2805I2S::~c_OutputWS2805I2S"}));
}

void test_OutputWS2805I2S_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2805I2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputWS2805::Begin", "c_OutputWS2805::GetStatus", "c_OutputWS2805::ISR_StartNewFrame", "c_OutputWS2805::PauseOutput", "c_OutputWS2805::SetConfig", "c_OutputWS2805::SetOutputBufferSize", "c_OutputWS2805I2S::Begin", "c_OutputWS2805I2S::CalculateFrameBitSlices", "c_OutputWS2805I2S::GetStatus", "c_OutputWS2805I2S::ISR_GetNextDataSlicesToSend", "c_OutputWS2805I2S::ISR_SetUpNextDataToSend", "c_OutputWS2805I2S::ISR_StartNewDataFrame", "c_OutputWS2805I2S::PauseOutput", "c_OutputWS2805I2S::SetConfig", "c_OutputWS2805I2S::SetDefaultDataValue", "c_OutputWS2805I2S::SetOutputBufferSize", "c_OutputWS2805I2S::c_OutputWS2805I2S", "c_OutputWS2805I2S::~c_OutputWS2805I2S"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"CalculateFrameBitSlices(", "Copyright(", "DEBUG_V(", "EnableOutput(", "F(", "GetDataSlicesToSendBase(", "GetI2sDriver(", "GetNumTimeSlicesForTargetTimeNS(", "INC_WS2805_I2S_DEBUG_COUNTER(", "ISR_GetNextDataSlicesToSend(", "ISR_SetUpNextDataToSend(", "ISR_StartNewDataFrame(", "IsPaused(", "JsonWrite(", "PauseOutput(", "RegisterSlotDevice(", "RemoveSlotDevice(", "SetDefaultDataValue(", "SetDefaultDataValueBase(", "SetGpio(", "StartNewFrameBase(", "String(", "c_OutputWS2805(", "c_OutputWS2805I2S(", "defined(", "gpio_num_t(", "memset(", "state(", "uint(", "uint32_t("}));
}
