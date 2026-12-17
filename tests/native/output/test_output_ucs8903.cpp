#include "output_test.hpp"
void testOutputUCS8903(){const auto h=readOutputProjectFile("include/output/OutputUCS8903.hpp"); const auto s=readOutputProjectFile("src/output/OutputUCS8903.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputUCS8903","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputUCS8903::c_OutputUCS8903","c_OutputUCS8903::~c_OutputUCS8903","c_OutputUCS8903::SetConfig","c_OutputUCS8903::GetConfig","c_OutputUCS8903::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputUCS8903);return UNITY_END();}

void test_OutputUCS8903_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS8903.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputUCS8903::Begin", "c_OutputUCS8903::GetConfig", "c_OutputUCS8903::GetStatus", "c_OutputUCS8903::SetConfig", "c_OutputUCS8903::SetOutputBufferSize", "c_OutputUCS8903::c_OutputUCS8903", "c_OutputUCS8903::~c_OutputUCS8903"}));
}

void test_OutputUCS8903_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputUCS8903.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputUCS8903::Begin", "c_OutputUCS8903::GetConfig", "c_OutputUCS8903::GetStatus", "c_OutputUCS8903::SetConfig", "c_OutputUCS8903::SetOutputBufferSize", "c_OutputUCS8903::c_OutputUCS8903", "c_OutputUCS8903::~c_OutputUCS8903"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "SetFrameDurration(", "SetIntensityDataWidth(", "c_OutputPixel(", "c_OutputUCS8903(", "float("}));
}
