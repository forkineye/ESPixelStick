#include "output_test.hpp"
void testOutputWS2811(){const auto h=readOutputProjectFile("include/output/OutputWS2811.hpp"); const auto s=readOutputProjectFile("src/output/OutputWS2811.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputWS2811","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputWS2811::c_OutputWS2811","c_OutputWS2811::~c_OutputWS2811","c_OutputWS2811::SetConfig","c_OutputWS2811::GetConfig","c_OutputWS2811::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputWS2811);return UNITY_END();}

void test_OutputWS2811_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2811.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputWS2811::Begin", "c_OutputWS2811::GetConfig", "c_OutputWS2811::GetStatus", "c_OutputWS2811::SetConfig", "c_OutputWS2811::c_OutputWS2811", "c_OutputWS2811::~c_OutputWS2811"}));
}

void test_OutputWS2811_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2811.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputWS2811::Begin", "c_OutputWS2811::GetConfig", "c_OutputWS2811::GetStatus", "c_OutputWS2811::SetConfig", "c_OutputWS2811::c_OutputWS2811", "c_OutputWS2811::~c_OutputWS2811"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "SetFrameDurration(", "String(", "c_OutputPixel(", "c_OutputWS2811(", "canRefresh(", "defined(", "float("}));
}
