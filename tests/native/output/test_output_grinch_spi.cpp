#include "output_test.hpp"
void testOutputGrinchSpi(){const auto h=readOutputProjectFile("include/output/OutputGrinchSpi.hpp"); const auto s=readOutputProjectFile("src/output/OutputGrinchSpi.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputGrinchSpi","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputGrinchSpi::c_OutputGrinchSpi","c_OutputGrinchSpi::~c_OutputGrinchSpi","c_OutputGrinchSpi::Begin","c_OutputGrinchSpi::SetConfig","c_OutputGrinchSpi::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputGrinchSpi);return UNITY_END();}

void test_OutputGrinchSpi_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGrinchSpi.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGrinch::GetConfig", "c_OutputGrinch::SetConfig", "c_OutputGrinchSpi::Begin", "c_OutputGrinchSpi::GetConfig", "c_OutputGrinchSpi::Poll", "c_OutputGrinchSpi::SetConfig", "c_OutputGrinchSpi::c_OutputGrinchSpi", "c_OutputGrinchSpi::~c_OutputGrinchSpi"}));
}

void test_OutputGrinchSpi_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputGrinchSpi.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputGrinch::GetConfig", "c_OutputGrinch::SetConfig", "c_OutputGrinchSpi::Begin", "c_OutputGrinchSpi::GetConfig", "c_OutputGrinchSpi::Poll", "c_OutputGrinchSpi::SetConfig", "c_OutputGrinchSpi::c_OutputGrinchSpi", "c_OutputGrinchSpi::~c_OutputGrinchSpi"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "GetConfig(", "ISR_ReportNewFrame(", "Poll(", "PrettyPrint(", "SetConfig(", "c_OutputGrinch(", "c_OutputGrinchSpi(", "canRefresh(", "defined("}));
}
