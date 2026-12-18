#include "output_test.hpp"
void testOutputSpi(){const auto h=readOutputProjectFile("include/output/OutputSpi.hpp"); const auto s=readOutputProjectFile("src/output/OutputSpi.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputSpi","Begin","SetConfig","GetConfig","WriteData","Process"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputSpi::c_OutputSpi","c_OutputSpi::~c_OutputSpi","c_OutputSpi::Begin","c_OutputSpi::SetConfig","c_OutputSpi::GetConfig","c_OutputSpi::Process"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputSpi);return UNITY_END();}
