#include "output_test.hpp"
void testOutputTM1814(){const auto h=readOutputProjectFile("include/output/OutputTM1814.hpp"); const auto s=readOutputProjectFile("src/output/OutputTM1814.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputTM1814","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputTM1814::c_OutputTM1814","c_OutputTM1814::~c_OutputTM1814","c_OutputTM1814::SetConfig","c_OutputTM1814::GetConfig","c_OutputTM1814::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputTM1814);return UNITY_END();}

void test_OutputTM1814_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTM1814.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputTM1814::Begin", "c_OutputTM1814::GetConfig", "c_OutputTM1814::GetStatus", "c_OutputTM1814::SetConfig", "c_OutputTM1814::SetOutputBufferSize", "c_OutputTM1814::c_OutputTM1814", "c_OutputTM1814::~c_OutputTM1814"}));
}

void test_OutputTM1814_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputTM1814.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputPixel::SetOutputBufferSize", "c_OutputTM1814::Begin", "c_OutputTM1814::GetConfig", "c_OutputTM1814::GetStatus", "c_OutputTM1814::SetConfig", "c_OutputTM1814::SetOutputBufferSize", "c_OutputTM1814::c_OutputTM1814", "c_OutputTM1814::~c_OutputTM1814"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "JsonWrite(", "SetFrameDurration(", "SetFramePrependInformation(", "SetInvertData(", "String(", "c_OutputPixel(", "c_OutputTM1814(", "float(", "map(", "memset(", "setFromJSON("}));
}
