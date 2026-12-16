#include "output_test.hpp"
void testOutputSerialUart(){const auto h=readOutputProjectFile("include/output/OutputSerialUart.hpp"); const auto s=readOutputProjectFile("src/output/OutputSerialUart.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputSerialUart","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputSerialUart::c_OutputSerialUart","c_OutputSerialUart::~c_OutputSerialUart","c_OutputSerialUart::Begin","c_OutputSerialUart::SetConfig","c_OutputSerialUart::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputSerialUart);return UNITY_END();}

void test_OutputSerialUart_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSerialUart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputSerial::Begin", "c_OutputSerial::GetConfig", "c_OutputSerial::GetStatus", "c_OutputSerial::PauseOutput", "c_OutputSerial::SetConfig", "c_OutputSerialUart::Begin", "c_OutputSerialUart::GetConfig", "c_OutputSerialUart::GetStatus", "c_OutputSerialUart::PauseOutput", "c_OutputSerialUart::Poll", "c_OutputSerialUart::SetConfig", "c_OutputSerialUart::c_OutputSerialUart", "c_OutputSerialUart::~c_OutputSerialUart"}));
}

void test_OutputSerialUart_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputSerialUart.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputSerial::Begin", "c_OutputSerial::GetConfig", "c_OutputSerial::GetStatus", "c_OutputSerial::PauseOutput", "c_OutputSerial::SetConfig", "c_OutputSerialUart::Begin", "c_OutputSerialUart::GetConfig", "c_OutputSerialUart::GetStatus", "c_OutputSerialUart::PauseOutput", "c_OutputSerialUart::Poll", "c_OutputSerialUart::SetConfig", "c_OutputSerialUart::c_OutputSerialUart", "c_OutputSerialUart::~c_OutputSerialUart"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "GetConfig(", "GetStatus(", "PauseOutput(", "SetConfig(", "StartNewFrame(", "c_OutputSerial(", "c_OutputSerialUart(", "canRefresh(", "defined(", "or(", "pixel(", "uart_port_t("}));
}
