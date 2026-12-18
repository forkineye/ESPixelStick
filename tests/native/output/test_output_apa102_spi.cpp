#include "output_test.hpp"
void testOutputAPA102Spi(){const auto h=readOutputProjectFile("include/output/OutputAPA102Spi.hpp"); const auto s=readOutputProjectFile("src/output/OutputAPA102Spi.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputAPA102Spi","Begin","GetConfig","SetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputAPA102Spi::c_OutputAPA102Spi","c_OutputAPA102Spi::~c_OutputAPA102Spi","c_OutputAPA102Spi::Begin","c_OutputAPA102Spi::GetConfig","c_OutputAPA102Spi::SetConfig","c_OutputAPA102Spi::WriteData"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputAPA102Spi);return UNITY_END();}

void test_OutputAPA102Spi_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputAPA102Spi.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputAPA102::GetConfig", "c_OutputAPA102::SetConfig", "c_OutputAPA102Spi::Begin", "c_OutputAPA102Spi::GetConfig", "c_OutputAPA102Spi::Poll", "c_OutputAPA102Spi::SetConfig", "c_OutputAPA102Spi::c_OutputAPA102Spi", "c_OutputAPA102Spi::~c_OutputAPA102Spi"}));
}

void test_OutputSpi_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSpi.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputSpi::Begin", "c_OutputSpi::GetConfig", "c_OutputSpi::ISR_GetNextIntensityToSend", "c_OutputSpi::ISR_MoreDataToSend", "c_OutputSpi::Poll", "c_OutputSpi::SendIntensityData", "c_OutputSpi::SetConfig", "c_OutputSpi::StartNewFrame", "c_OutputSpi::c_OutputSpi", "c_OutputSpi::~c_OutputSpi"}));
}

void test_OutputAPA102Spi_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputAPA102Spi.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputAPA102::GetConfig", "c_OutputAPA102::SetConfig", "c_OutputAPA102Spi::Begin", "c_OutputAPA102Spi::GetConfig", "c_OutputAPA102Spi::Poll", "c_OutputAPA102Spi::SetConfig", "c_OutputAPA102Spi::c_OutputAPA102Spi", "c_OutputAPA102Spi::~c_OutputAPA102Spi"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "GetConfig(", "ISR_ReportNewFrame(", "Poll(", "SetConfig(", "SetFrameAppendInformation(", "SetFramePrependInformation(", "SetPixelPrependInformation(", "c_OutputAPA102(", "c_OutputAPA102Spi(", "canRefresh(", "defined("}));
}

void test_OutputSpi_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSpi.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputSpi::Begin", "c_OutputSpi::GetConfig", "c_OutputSpi::ISR_GetNextIntensityToSend", "c_OutputSpi::ISR_MoreDataToSend", "c_OutputSpi::Poll", "c_OutputSpi::SendIntensityData", "c_OutputSpi::SetConfig", "c_OutputSpi::StartNewFrame", "c_OutputSpi::c_OutputSpi", "c_OutputSpi::~c_OutputSpi"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "ESP_ERROR_CHECK(", "F(", "GetTaskHandle(", "ISR_GetNextIntensityToSend(", "ISR_MoreDataToSend(", "ISR_StartNewFrame(", "JsonWrite(", "RequestReboot(", "ResetGpio(", "SendIntensityData(", "SendSpiIntensityDataTask(", "StartNewFrame(", "String(", "byte(", "c_OutputSpi(", "defined(", "digitalWrite(", "gpio_num_t(", "memset(", "pinMode(", "println(", "pvPortMalloc(", "setFromJSON(", "spi_bus_add_device(", "spi_bus_initialize(", "spi_device_acquire_bus(", "spi_device_get_trans_result(", "spi_device_queue_trans(", "spi_transfer_callback(", "strobe(", "uint32_t(", "vTaskResume(", "vTaskSuspend(", "xTaskCreate("}));
}
