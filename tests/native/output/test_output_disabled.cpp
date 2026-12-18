#include "output_test.hpp"
void testOutputDisabled(){const auto h=readOutputProjectFile("include/output/OutputDisabled.hpp"); const auto s=readOutputProjectFile("src/output/OutputDisabled.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputDisabled","SetConfig","GetConfig","Process","GetDriverName"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputDisabled::c_OutputDisabled","c_OutputDisabled::~c_OutputDisabled","c_OutputDisabled::GetStatus","c_OutputDisabled::SetConfig","c_OutputDisabled::GetConfig","c_OutputDisabled::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputDisabled);return UNITY_END();}

void test_OutputDisabled_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputDisabled.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputDisabled::Begin", "c_OutputDisabled::GetConfig", "c_OutputDisabled::GetStatus", "c_OutputDisabled::Poll", "c_OutputDisabled::SetConfig", "c_OutputDisabled::c_OutputDisabled", "c_OutputDisabled::~c_OutputDisabled"}));
}

void test_OutputDisabled_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputDisabled.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputDisabled::Begin", "c_OutputDisabled::GetConfig", "c_OutputDisabled::GetStatus", "c_OutputDisabled::Poll", "c_OutputDisabled::SetConfig", "c_OutputDisabled::c_OutputDisabled", "c_OutputDisabled::~c_OutputDisabled"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "c_OutputCommon(", "c_OutputDisabled("}));
}
