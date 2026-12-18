#include "output_test.hpp"
void testOutputGS8208Uart(){const auto h=readOutputProjectFile("include/output/OutputGS8208Uart.hpp"); const auto s=readOutputProjectFile("src/output/OutputGS8208Uart.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputGS8208Uart","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputGS8208Uart::c_OutputGS8208Uart","c_OutputGS8208Uart::~c_OutputGS8208Uart","c_OutputGS8208Uart::Begin","c_OutputGS8208Uart::SetConfig","c_OutputGS8208Uart::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputGS8208Uart);return UNITY_END();}

void test_OutputGS8208Uart_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGS8208Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGS8208::Begin", "c_OutputGS8208::GetConfig", "c_OutputGS8208::GetStatus", "c_OutputGS8208::PauseOutput", "c_OutputGS8208::SetConfig", "c_OutputGS8208Uart::Begin", "c_OutputGS8208Uart::GetConfig", "c_OutputGS8208Uart::GetStatus", "c_OutputGS8208Uart::PauseOutput", "c_OutputGS8208Uart::Poll", "c_OutputGS8208Uart::SetConfig", "c_OutputGS8208Uart::c_OutputGS8208Uart", "c_OutputGS8208Uart::~c_OutputGS8208Uart"}));
}

void test_OutputGS8208Uart_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGS8208Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGS8208::Begin", "c_OutputGS8208::GetConfig", "c_OutputGS8208::GetStatus", "c_OutputGS8208::PauseOutput", "c_OutputGS8208::SetConfig", "c_OutputGS8208Uart::Begin", "c_OutputGS8208Uart::GetConfig", "c_OutputGS8208Uart::GetStatus", "c_OutputGS8208Uart::PauseOutput", "c_OutputGS8208Uart::Poll", "c_OutputGS8208Uart::SetConfig", "c_OutputGS8208Uart::c_OutputGS8208Uart", "c_OutputGS8208Uart::~c_OutputGS8208Uart"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetConfig(", "GetStatus(", "PauseOutput(", "SetConfig(", "SetFrameAppendInformation(", "SetFramePrependInformation(", "SetIntensityBitTimeInUS(", "SetPixelPrependInformation(", "StartNewFrame(", "String(", "c_OutputGS8208(", "c_OutputGS8208Uart(", "canRefresh(", "defined(", "float(", "gpio_num_t(", "millis(", "uart_port_t("}));
}
