#include "output_test.hpp"
void testOutputUCS1903Uart(){const auto h=readOutputProjectFile("include/output/OutputUCS1903Uart.hpp"); const auto s=readOutputProjectFile("src/output/OutputUCS1903Uart.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputUCS1903Uart","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputUCS1903Uart::c_OutputUCS1903Uart","c_OutputUCS1903Uart::~c_OutputUCS1903Uart","c_OutputUCS1903Uart::Begin","c_OutputUCS1903Uart::SetConfig","c_OutputUCS1903Uart::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputUCS1903Uart);return UNITY_END();}

void test_OutputUCS1903Uart_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS1903Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputUCS1903::Begin", "c_OutputUCS1903::GetConfig", "c_OutputUCS1903::GetStatus", "c_OutputUCS1903::PauseOutput", "c_OutputUCS1903::SetConfig", "c_OutputUCS1903Uart::Begin", "c_OutputUCS1903Uart::GetConfig", "c_OutputUCS1903Uart::GetStatus", "c_OutputUCS1903Uart::PauseOutput", "c_OutputUCS1903Uart::Poll", "c_OutputUCS1903Uart::SetConfig", "c_OutputUCS1903Uart::c_OutputUCS1903Uart", "c_OutputUCS1903Uart::~c_OutputUCS1903Uart"}));
}

void test_OutputUCS1903Uart_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS1903Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputUCS1903::Begin", "c_OutputUCS1903::GetConfig", "c_OutputUCS1903::GetStatus", "c_OutputUCS1903::PauseOutput", "c_OutputUCS1903::SetConfig", "c_OutputUCS1903Uart::Begin", "c_OutputUCS1903Uart::GetConfig", "c_OutputUCS1903Uart::GetStatus", "c_OutputUCS1903Uart::PauseOutput", "c_OutputUCS1903Uart::Poll", "c_OutputUCS1903Uart::SetConfig", "c_OutputUCS1903Uart::c_OutputUCS1903Uart", "c_OutputUCS1903Uart::~c_OutputUCS1903Uart"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetConfig(", "GetStatus(", "PauseOutput(", "SetConfig(", "SetIntensityBitTimeInUS(", "StartNewFrame(", "String(", "c_OutputUCS1903(", "c_OutputUCS1903Uart(", "canRefresh(", "defined(", "float(", "gpio_num_t(", "int(", "uart_port_t("}));
}
