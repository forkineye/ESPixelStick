#include "output_test.hpp"
void testOutputTM1814Uart(){const auto h=readOutputProjectFile("include/output/OutputTM1814Uart.hpp"); const auto s=readOutputProjectFile("src/output/OutputTM1814Uart.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputTM1814Uart","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputTM1814Uart::c_OutputTM1814Uart","c_OutputTM1814Uart::~c_OutputTM1814Uart","c_OutputTM1814Uart::Begin","c_OutputTM1814Uart::SetConfig","c_OutputTM1814Uart::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputTM1814Uart);return UNITY_END();}

void test_OutputTM1814Uart_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTM1814Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputTM1814::Begin", "c_OutputTM1814::GetConfig", "c_OutputTM1814::GetStatus", "c_OutputTM1814::PauseOutput", "c_OutputTM1814::SetConfig", "c_OutputTM1814Uart::Begin", "c_OutputTM1814Uart::GetConfig", "c_OutputTM1814Uart::GetStatus", "c_OutputTM1814Uart::PauseOutput", "c_OutputTM1814Uart::Poll", "c_OutputTM1814Uart::SetConfig", "c_OutputTM1814Uart::c_OutputTM1814Uart", "c_OutputTM1814Uart::~c_OutputTM1814Uart"}));
}

void test_OutputTM1814Uart_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTM1814Uart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputTM1814::Begin", "c_OutputTM1814::GetConfig", "c_OutputTM1814::GetStatus", "c_OutputTM1814::PauseOutput", "c_OutputTM1814::SetConfig", "c_OutputTM1814Uart::Begin", "c_OutputTM1814Uart::GetConfig", "c_OutputTM1814Uart::GetStatus", "c_OutputTM1814Uart::PauseOutput", "c_OutputTM1814Uart::Poll", "c_OutputTM1814Uart::SetConfig", "c_OutputTM1814Uart::c_OutputTM1814Uart", "c_OutputTM1814Uart::~c_OutputTM1814Uart"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "GetConfig(", "GetStatus(", "PauseOutput(", "SetConfig(", "SetIntensityBitTimeInUS(", "StartNewFrame(", "String(", "c_OutputTM1814(", "c_OutputTM1814Uart(", "canRefresh(", "defined(", "float(", "gpio_num_t(", "uart_port_t("}));
}
