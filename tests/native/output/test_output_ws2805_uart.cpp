#include "output_test.hpp"

void testOutputWS2805Uart()
{
    const auto h = readOutputProjectFile("include/output/OutputWS2805Uart.hpp");
    const auto s = readOutputProjectFile("src/output/OutputWS2805Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(h, {"class c_OutputWS2805Uart", "Begin", "SetConfig", "GetConfig", "GetStatus", "Poll", "PauseOutput"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(s, {"c_OutputWS2805Uart::c_OutputWS2805Uart", "c_OutputWS2805Uart::~c_OutputWS2805Uart", "c_OutputWS2805Uart::Begin", "c_OutputWS2805Uart::SetConfig", "c_OutputWS2805Uart::GetConfig", "c_OutputWS2805Uart::GetStatus"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOutputWS2805Uart);
    RUN_TEST(test_OutputWS2805Uart_CompleteFunctionContract);
    RUN_TEST(test_OutputWS2805Uart_EveryOperationContract);
    return UNITY_END();
}

void test_OutputWS2805Uart_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2805Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputWS2805::Begin", "c_OutputWS2805::GetConfig", "c_OutputWS2805::GetStatus", "c_OutputWS2805::PauseOutput", "c_OutputWS2805::SetConfig", "c_OutputWS2805Uart::Begin", "c_OutputWS2805Uart::GetConfig", "c_OutputWS2805Uart::GetStatus", "c_OutputWS2805Uart::PauseOutput", "c_OutputWS2805Uart::Poll", "c_OutputWS2805Uart::SetConfig", "c_OutputWS2805Uart::c_OutputWS2805Uart", "c_OutputWS2805Uart::~c_OutputWS2805Uart"}));
}

void test_OutputWS2805Uart_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2805Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputWS2805::Begin", "c_OutputWS2805::GetConfig", "c_OutputWS2805::GetStatus", "c_OutputWS2805::PauseOutput", "c_OutputWS2805::SetConfig", "c_OutputWS2805Uart::Begin", "c_OutputWS2805Uart::GetConfig", "c_OutputWS2805Uart::GetStatus", "c_OutputWS2805Uart::PauseOutput", "c_OutputWS2805Uart::Poll", "c_OutputWS2805Uart::SetConfig", "c_OutputWS2805Uart::c_OutputWS2805Uart", "c_OutputWS2805Uart::~c_OutputWS2805Uart"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetConfig(", "GetStatus(", "PauseOutput(", "SetConfig(", "SetIntensityBitTimeInUS(", "StartNewFrame(", "String(", "WS2805_PIXEL_UART_BAUDRATE(", "c_OutputWS2805(", "c_OutputWS2805Uart(", "canRefresh(", "defined(", "float(", "gpio_num_t(", "millis(", "uart_port_t("}));
}
