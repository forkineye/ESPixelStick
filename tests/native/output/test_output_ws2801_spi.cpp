#include "output_test.hpp"
void testOutputWS2801Spi(){const auto h=readOutputProjectFile("include/output/OutputWS2801Spi.hpp"); const auto s=readOutputProjectFile("src/output/OutputWS2801Spi.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputWS2801Spi","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputWS2801Spi::c_OutputWS2801Spi","c_OutputWS2801Spi::~c_OutputWS2801Spi","c_OutputWS2801Spi::Begin","c_OutputWS2801Spi::SetConfig","c_OutputWS2801Spi::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputWS2801Spi);return UNITY_END();}

void test_OutputWS2801Spi_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2801Spi.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputWS2801::GetConfig", "c_OutputWS2801::SetConfig", "c_OutputWS2801Spi::Begin", "c_OutputWS2801Spi::GetConfig", "c_OutputWS2801Spi::Poll", "c_OutputWS2801Spi::SetConfig", "c_OutputWS2801Spi::c_OutputWS2801Spi", "c_OutputWS2801Spi::~c_OutputWS2801Spi"}));
}

void test_OutputWS2801Spi_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputWS2801Spi.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputWS2801::GetConfig", "c_OutputWS2801::SetConfig", "c_OutputWS2801Spi::Begin", "c_OutputWS2801Spi::GetConfig", "c_OutputWS2801Spi::Poll", "c_OutputWS2801Spi::SetConfig", "c_OutputWS2801Spi::c_OutputWS2801Spi", "c_OutputWS2801Spi::~c_OutputWS2801Spi"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Begin(", "Copyright(", "GetConfig(", "ISR_ReportNewFrame(", "Poll(", "SetConfig(", "c_OutputWS2801(", "c_OutputWS2801Spi(", "canRefresh(", "defined("}));
}
