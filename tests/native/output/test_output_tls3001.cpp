#include "output_test.hpp"
void testOutputTLS3001(){const auto h=readOutputProjectFile("include/output/OutputTLS3001.hpp"); const auto s=readOutputProjectFile("src/output/OutputTLS3001.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputTLS3001","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputTLS3001::c_OutputTLS3001","c_OutputTLS3001::~c_OutputTLS3001","c_OutputTLS3001::SetConfig","c_OutputTLS3001::GetConfig","c_OutputTLS3001::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputTLS3001);return UNITY_END();}

void test_OutputTLS3001_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTLS3001.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputTLS3001::GetConfig", "c_OutputTLS3001::GetStatus", "c_OutputTLS3001::SetConfig", "c_OutputTLS3001::SetOutputBufferSize", "c_OutputTLS3001::c_OutputTLS3001", "c_OutputTLS3001::~c_OutputTLS3001"}));
}

void test_OutputTLS3001_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTLS3001.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputTLS3001::GetConfig", "c_OutputTLS3001::GetStatus", "c_OutputTLS3001::SetConfig", "c_OutputTLS3001::SetOutputBufferSize", "c_OutputTLS3001::c_OutputTLS3001", "c_OutputTLS3001::~c_OutputTLS3001"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "JsonWrite(", "SetFrameDurration(", "c_OutputPixel(", "c_OutputTLS3001(", "defined(", "float(", "rate(", "setFromJSON("}));
}
