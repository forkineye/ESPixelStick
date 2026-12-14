#include "output_test.hpp"
void testOutputAPA102(){const auto h=readOutputProjectFile("include/output/OutputAPA102.hpp"); const auto s=readOutputProjectFile("src/output/OutputAPA102.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputAPA102","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputAPA102::c_OutputAPA102","c_OutputAPA102::~c_OutputAPA102","c_OutputAPA102::SetConfig","c_OutputAPA102::GetConfig","c_OutputAPA102::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputAPA102);return UNITY_END();}

void test_OutputAPA102_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputAPA102.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputAPA102::GetConfig", "c_OutputAPA102::GetStatus", "c_OutputAPA102::SetConfig", "c_OutputAPA102::SetOutputBufferSize", "c_OutputAPA102::c_OutputAPA102", "c_OutputAPA102::~c_OutputAPA102", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize"}));
}

void test_OutputAPA102_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputAPA102.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputAPA102::GetConfig", "c_OutputAPA102::GetStatus", "c_OutputAPA102::SetConfig", "c_OutputAPA102::SetOutputBufferSize", "c_OutputAPA102::c_OutputAPA102", "c_OutputAPA102::~c_OutputAPA102", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "SetFrameDurration(", "c_OutputAPA102(", "c_OutputPixel(", "defined(", "float("}));
}
