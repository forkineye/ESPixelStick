#include "output_test.hpp"
void testOutputUCS1903(){const auto h=readOutputProjectFile("include/output/OutputUCS1903.hpp"); const auto s=readOutputProjectFile("src/output/OutputUCS1903.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputUCS1903","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputUCS1903::c_OutputUCS1903","c_OutputUCS1903::~c_OutputUCS1903","c_OutputUCS1903::SetConfig","c_OutputUCS1903::GetConfig","c_OutputUCS1903::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputUCS1903);return UNITY_END();}

void test_OutputUCS1903_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS1903.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputUCS1903::Begin", "c_OutputUCS1903::GetConfig", "c_OutputUCS1903::GetStatus", "c_OutputUCS1903::SetConfig", "c_OutputUCS1903::SetOutputBufferSize", "c_OutputUCS1903::c_OutputUCS1903", "c_OutputUCS1903::~c_OutputUCS1903"}));
}

void test_OutputUCS1903_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS1903.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputUCS1903::Begin", "c_OutputUCS1903::GetConfig", "c_OutputUCS1903::GetStatus", "c_OutputUCS1903::SetConfig", "c_OutputUCS1903::SetOutputBufferSize", "c_OutputUCS1903::c_OutputUCS1903", "c_OutputUCS1903::~c_OutputUCS1903"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "GET_PERI_REG_MASK(", "SetFrameDurration(", "UART_INT_ST(", "c_OutputPixel(", "c_OutputUCS1903(", "float("}));
}
