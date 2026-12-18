#include "output_test.hpp"
void testOutputWS2801(){const auto h=readOutputProjectFile("include/output/OutputWS2801.hpp"); const auto s=readOutputProjectFile("src/output/OutputWS2801.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputWS2801","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputWS2801::c_OutputWS2801","c_OutputWS2801::~c_OutputWS2801","c_OutputWS2801::SetConfig","c_OutputWS2801::GetConfig","c_OutputWS2801::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputWS2801);return UNITY_END();}

void test_OutputWS2801_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2801.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputWS2801::GetConfig", "c_OutputWS2801::GetStatus", "c_OutputWS2801::SetConfig", "c_OutputWS2801::SetOutputBufferSize", "c_OutputWS2801::c_OutputWS2801", "c_OutputWS2801::~c_OutputWS2801"}));
}

void test_OutputWS2801_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2801.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputWS2801::GetConfig", "c_OutputWS2801::GetStatus", "c_OutputWS2801::SetConfig", "c_OutputWS2801::SetOutputBufferSize", "c_OutputWS2801::c_OutputWS2801", "c_OutputWS2801::~c_OutputWS2801"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "SetFrameDurration(", "c_OutputPixel(", "c_OutputWS2801(", "float("}));
}
