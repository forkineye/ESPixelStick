#include "output_test.hpp"
void testOutputGECEI2S(){const auto h=readOutputProjectFile("include/output/OutputGECEI2S.hpp"); const auto s=readOutputProjectFile("src/output/OutputGECEI2S.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputGECEI2S","Begin","GetConfig","SetConfig","SendData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputGECEI2S::c_OutputGECEI2S","c_OutputGECEI2S::~c_OutputGECEI2S","c_OutputGECEI2S::Begin","c_OutputGECEI2S::SetConfig","c_OutputGECEI2S::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputGECEI2S);return UNITY_END();}

void test_OutputGECEI2S_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGECEI2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGECE::Begin", "c_OutputGECE::GetStatus", "c_OutputGECE::ISR_StartNewFrame", "c_OutputGECE::PauseOutput", "c_OutputGECE::SetConfig", "c_OutputGECE::SetOutputBufferSize", "c_OutputGECEI2S::Begin", "c_OutputGECEI2S::CalculateFrameBitSlices", "c_OutputGECEI2S::GetStatus", "c_OutputGECEI2S::ISR_GetNextDataSlicesToSend", "c_OutputGECEI2S::ISR_SetUpNextDataToSend", "c_OutputGECEI2S::ISR_StartNewDataFrame", "c_OutputGECEI2S::PauseOutput", "c_OutputGECEI2S::SetConfig", "c_OutputGECEI2S::SetDefaultDataValue", "c_OutputGECEI2S::SetOutputBufferSize", "c_OutputGECEI2S::c_OutputGECEI2S", "c_OutputGECEI2S::~c_OutputGECEI2S", "c_OutputPixel::ClearGecePixelId", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputPixel::ISR_PixelSendGECEIntensity"}));
}

void test_OutputI2S_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputI2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputI2S::Begin", "c_OutputI2S::EnableOutput", "c_OutputI2S::GetNumTimeSlicesForTargetTimeNS", "c_OutputI2S::GetStatus", "c_OutputI2S::ISR_Handler", "c_OutputI2S::ISR_MoveToNextPort", "c_OutputI2S::RegisterSlotDevice", "c_OutputI2S::RemoveSlotDevice", "c_OutputI2S::SetGpio", "c_OutputI2S::c_OutputI2S", "c_OutputI2S::~c_OutputI2S"}));
}

void test_OutputGECEI2S_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGECEI2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGECE::Begin", "c_OutputGECE::GetStatus", "c_OutputGECE::ISR_StartNewFrame", "c_OutputGECE::PauseOutput", "c_OutputGECE::SetConfig", "c_OutputGECE::SetOutputBufferSize", "c_OutputGECEI2S::Begin", "c_OutputGECEI2S::CalculateFrameBitSlices", "c_OutputGECEI2S::GetStatus", "c_OutputGECEI2S::ISR_GetNextDataSlicesToSend", "c_OutputGECEI2S::ISR_SetUpNextDataToSend", "c_OutputGECEI2S::ISR_StartNewDataFrame", "c_OutputGECEI2S::PauseOutput", "c_OutputGECEI2S::SetConfig", "c_OutputGECEI2S::SetDefaultDataValue", "c_OutputGECEI2S::SetOutputBufferSize", "c_OutputGECEI2S::c_OutputGECEI2S", "c_OutputGECEI2S::~c_OutputGECEI2S", "c_OutputPixel::ClearGecePixelId", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_MoreDataToSend", "c_OutputPixel::ISR_PixelSendGECEIntensity"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"CalculateFrameBitSlices(", "Copyright(", "DEBUG_V(", "EnableOutput(", "GetDataSlicesToSendBase(", "GetGecePixelId(", "GetI2sDriver(", "GetNumTimeSlicesForTargetTimeNS(", "GetStatus(", "INC_GECE_I2S_DEBUG_COUNTERS(", "ISR_GetNextDataSlicesToSend(", "ISR_SetUpNextDataToSend(", "ISR_StartNewDataFrame(", "IsPaused(", "JsonWrite(", "PauseOutput(", "RegisterSlotDevice(", "RemoveSlotDevice(", "SET_GECE_I2S_DEBUG_COUNTERS(", "SetDefaultDataValue(", "SetDefaultDataValueBase(", "SetGpio(", "StartNewFrameBase(", "String(", "c_OutputGECE(", "c_OutputGECEI2S(", "defined(", "gpio_num_t(", "memset(", "uint32_t("}));
}

void test_OutputI2S_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputI2S.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputI2S::Begin", "c_OutputI2S::EnableOutput", "c_OutputI2S::GetNumTimeSlicesForTargetTimeNS", "c_OutputI2S::GetStatus", "c_OutputI2S::ISR_Handler", "c_OutputI2S::ISR_MoveToNextPort", "c_OutputI2S::RegisterSlotDevice", "c_OutputI2S::RemoveSlotDevice", "c_OutputI2S::SetGpio", "c_OutputI2S::c_OutputI2S", "c_OutputI2S::~c_OutputI2S"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "F(", "GetNextIntensityBitSlices(", "I2S_DEBUG_COUNTER(", "I2S_DEBUG_INC_COUNTER(", "IRQ_Handler(", "ISR_Handler(", "ISR_MoveToNextPort(", "RequestReboot(", "ResetGpio(", "SetDefaultDataValue(", "SetGpio(", "StartNewFrame(", "String(", "__attribute__(", "aligned(", "c_OutputI2S(", "defined(", "delayMicroseconds(", "driver_install(", "get_clockNS(", "gpio_num_t(", "iomux_set_signal(", "logcon(", "memset(", "send_dma(", "uint32_t("}));
}
