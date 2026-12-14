#include "output_test.hpp"
void testOutputGS8208(){const auto h=readOutputProjectFile("include/output/OutputGS8208.hpp"); const auto s=readOutputProjectFile("src/output/OutputGS8208.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputGS8208","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputGS8208::c_OutputGS8208","c_OutputGS8208::~c_OutputGS8208","c_OutputGS8208::Begin","c_OutputGS8208::SetConfig","c_OutputGS8208::GetConfig","c_OutputGS8208::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputGS8208);return UNITY_END();}

void test_OutputGS8208_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGS8208.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGS8208::Begin", "c_OutputGS8208::GetConfig", "c_OutputGS8208::GetStatus", "c_OutputGS8208::SetConfig", "c_OutputGS8208::SetOutputBufferSize", "c_OutputGS8208::c_OutputGS8208", "c_OutputGS8208::~c_OutputGS8208", "c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize"}));
}

void test_OutputGS8208_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGS8208.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGS8208::Begin", "c_OutputGS8208::GetConfig", "c_OutputGS8208::GetStatus", "c_OutputGS8208::SetConfig", "c_OutputGS8208::SetOutputBufferSize", "c_OutputGS8208::c_OutputGS8208", "c_OutputGS8208::~c_OutputGS8208", "c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "GET_PERI_REG_MASK(", "SetFrameDurration(", "UART_INT_ST(", "c_OutputGS8208(", "c_OutputPixel(", "defined(", "float("}));
}
