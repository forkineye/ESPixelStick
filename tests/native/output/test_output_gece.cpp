#include "output_test.hpp"
void testOutputGECE(){const auto h=readOutputProjectFile("include/output/OutputGECE.hpp"); const auto s=readOutputProjectFile("src/output/OutputGECE.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputGECE","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputGECE::c_OutputGECE","c_OutputGECE::~c_OutputGECE","c_OutputGECE::Begin","c_OutputGECE::SetConfig","c_OutputGECE::GetConfig","c_OutputGECE::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputGECE);return UNITY_END();}

void test_OutputGECE_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGECE.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGECE::Begin", "c_OutputGECE::GetConfig", "c_OutputGECE::GetStatus", "c_OutputGECE::Poll", "c_OutputGECE::SetConfig", "c_OutputGECE::SetOutputBufferSize", "c_OutputGECE::c_OutputGECE", "c_OutputGECE::validate", "c_OutputGECE::~c_OutputGECE", "c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize"}));
}

void test_OutputGECE_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGECE.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGECE::Begin", "c_OutputGECE::GetConfig", "c_OutputGECE::GetStatus", "c_OutputGECE::Poll", "c_OutputGECE::SetConfig", "c_OutputGECE::SetOutputBufferSize", "c_OutputGECE::c_OutputGECE", "c_OutputGECE::validate", "c_OutputGECE::~c_OutputGECE", "c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "GetPixelCount(", "SetFrameDurration(", "SetOutputBufferSize(", "SetPixelCount(", "String(", "c_OutputGECE(", "c_OutputPixel(", "defined(", "float(", "map(", "validate("}));
}
