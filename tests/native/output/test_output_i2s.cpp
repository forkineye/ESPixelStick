#include "output_test.hpp"
void testOutputI2S(){const auto h=readOutputProjectFile("include/output/OutputI2S.hpp"); const auto s=readOutputProjectFile("src/output/OutputI2S.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputI2S","Begin","Poll","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputI2S::c_OutputI2S","c_OutputI2S::~c_OutputI2S","c_OutputI2S::Begin","c_OutputI2S::Poll","c_OutputI2S::SetConfig","c_OutputI2S::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputI2S);return UNITY_END();}
