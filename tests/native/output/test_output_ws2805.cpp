#include "output_test.hpp"

void testOutputWS2805()
{
    const auto h = readOutputProjectFile("include/output/OutputWS2805.hpp");
    const auto s = readOutputProjectFile("src/output/OutputWS2805.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(h, {"class c_OutputWS2805", "Begin", "SetConfig", "GetConfig", "GetStatus", "GetDriverName"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(s, {"c_OutputWS2805::c_OutputWS2805", "c_OutputWS2805::~c_OutputWS2805", "c_OutputWS2805::Begin", "c_OutputWS2805::SetConfig", "c_OutputWS2805::GetConfig", "c_OutputWS2805::GetStatus"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOutputWS2805);
    RUN_TEST(test_OutputWS2805_CompleteFunctionContract);
    RUN_TEST(test_OutputWS2805_EveryOperationContract);
    return UNITY_END();
}

void test_OutputWS2805_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2805.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputWS2805::Begin", "c_OutputWS2805::GetConfig", "c_OutputWS2805::GetStatus", "c_OutputWS2805::SetConfig", "c_OutputWS2805::c_OutputWS2805", "c_OutputWS2805::~c_OutputWS2805"}));
}

void test_OutputWS2805_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2805.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputPixel::Begin", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::SetConfig", "c_OutputWS2805::Begin", "c_OutputWS2805::GetConfig", "c_OutputWS2805::GetStatus", "c_OutputWS2805::SetConfig", "c_OutputWS2805::c_OutputWS2805", "c_OutputWS2805::~c_OutputWS2805"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "F(", "SetFrameDurration(", "String(", "c_OutputPixel(", "c_OutputWS2805(", "canRefresh(", "defined(", "float("}));
}
