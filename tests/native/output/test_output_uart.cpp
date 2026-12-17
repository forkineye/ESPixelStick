#include "output_test.hpp"
void testOutputUart(){const auto h=readOutputProjectFile("include/output/OutputUart.hpp"); const auto s=readOutputProjectFile("src/output/OutputUart.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputUart","Begin","SetConfig","GetConfig","WriteData","Process"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputUart::c_OutputUart","c_OutputUart::~c_OutputUart","c_OutputUart::Begin","c_OutputUart::SetConfig","c_OutputUart::GetConfig","c_OutputUart::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputUart);return UNITY_END();}
