#include "output_test.hpp"
void testOutputUCS8903Uart(){const auto h=readOutputProjectFile("include/output/OutputUCS8903Uart.hpp"); const auto s=readOutputProjectFile("src/output/OutputUCS8903Uart.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputUCS8903Uart","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputUCS8903Uart::c_OutputUCS8903Uart","c_OutputUCS8903Uart::~c_OutputUCS8903Uart","c_OutputUCS8903Uart::Begin","c_OutputUCS8903Uart::SetConfig","c_OutputUCS8903Uart::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputUCS8903Uart);return UNITY_END();}

void test_OutputUCS8903Uart_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS8903Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputUCS8903::Begin", "c_OutputUCS8903::GetConfig", "c_OutputUCS8903::GetStatus", "c_OutputUCS8903::PauseOutput", "c_OutputUCS8903::SetConfig", "c_OutputUCS8903Uart::Begin", "c_OutputUCS8903Uart::GetConfig", "c_OutputUCS8903Uart::GetStatus", "c_OutputUCS8903Uart::PauseOutput", "c_OutputUCS8903Uart::Poll", "c_OutputUCS8903Uart::SetConfig", "c_OutputUCS8903Uart::c_OutputUCS8903Uart", "c_OutputUCS8903Uart::~c_OutputUCS8903Uart"}));
}

void test_OutputUCS8903Uart_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS8903Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputUCS8903::Begin", "c_OutputUCS8903::GetConfig", "c_OutputUCS8903::GetStatus", "c_OutputUCS8903::PauseOutput", "c_OutputUCS8903::SetConfig", "c_OutputUCS8903Uart::Begin", "c_OutputUCS8903Uart::GetConfig", "c_OutputUCS8903Uart::GetStatus", "c_OutputUCS8903Uart::PauseOutput", "c_OutputUCS8903Uart::Poll", "c_OutputUCS8903Uart::SetConfig", "c_OutputUCS8903Uart::c_OutputUCS8903Uart", "c_OutputUCS8903Uart::~c_OutputUCS8903Uart"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetConfig(", "GetStatus(", "PauseOutput(", "SetConfig(", "SetFrameAppendInformation(", "SetFramePrependInformation(", "SetIntensityBitTimeInUS(", "SetPixelPrependInformation(", "StartNewFrame(", "String(", "c_OutputUCS8903(", "c_OutputUCS8903Uart(", "canRefresh(", "defined(", "float(", "gpio_num_t(", "millis(", "uart_port_t(", "uint32_t("}));
}
