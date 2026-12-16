#include "output_test.hpp"
void testOutputWS2811Uart(){const auto h=readOutputProjectFile("include/output/OutputWS2811Uart.hpp"); const auto s=readOutputProjectFile("src/output/OutputWS2811Uart.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputWS2811Uart","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputWS2811Uart::c_OutputWS2811Uart","c_OutputWS2811Uart::~c_OutputWS2811Uart","c_OutputWS2811Uart::Begin","c_OutputWS2811Uart::SetConfig","c_OutputWS2811Uart::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputWS2811Uart);return UNITY_END();}

void test_OutputWS2811Uart_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2811Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputWS2811::Begin", "c_OutputWS2811::GetConfig", "c_OutputWS2811::GetStatus", "c_OutputWS2811::PauseOutput", "c_OutputWS2811::SetConfig", "c_OutputWS2811Uart::Begin", "c_OutputWS2811Uart::GetConfig", "c_OutputWS2811Uart::GetStatus", "c_OutputWS2811Uart::PauseOutput", "c_OutputWS2811Uart::Poll", "c_OutputWS2811Uart::SetConfig", "c_OutputWS2811Uart::c_OutputWS2811Uart", "c_OutputWS2811Uart::~c_OutputWS2811Uart"}));
}

void test_OutputWS2811Uart_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2811Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputWS2811::Begin", "c_OutputWS2811::GetConfig", "c_OutputWS2811::GetStatus", "c_OutputWS2811::PauseOutput", "c_OutputWS2811::SetConfig", "c_OutputWS2811Uart::Begin", "c_OutputWS2811Uart::GetConfig", "c_OutputWS2811Uart::GetStatus", "c_OutputWS2811Uart::PauseOutput", "c_OutputWS2811Uart::Poll", "c_OutputWS2811Uart::SetConfig", "c_OutputWS2811Uart::c_OutputWS2811Uart", "c_OutputWS2811Uart::~c_OutputWS2811Uart"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetConfig(", "GetStatus(", "PauseOutput(", "SetConfig(", "SetIntensityBitTimeInUS(", "StartNewFrame(", "String(", "WS2811_PIXEL_UART_BAUDRATE(", "c_OutputWS2811(", "c_OutputWS2811Uart(", "canRefresh(", "defined(", "float(", "gpio_num_t(", "millis(", "uart_port_t("}));
}
