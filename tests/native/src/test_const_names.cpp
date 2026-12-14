#include "src_test.hpp"

void testConstNameDefinitions()
{
    const std::string source = readSrcProjectFile("src/ConstNames.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"CN_network", "CN_wifi", "CN_hostname", "CN_input", "CN_output",
         "CN_channels", "CN_type", "CN_status", "CN_version",
         "CN_ESPixelStick", "CN_ESP32", "CN_ESP8266"}));
}

void testConstNameHeaderContract()
{
    const std::string header = readSrcProjectFile("include/ConstNames.hpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(header,
        {"CN_network", "CN_wifi", "CN_hostname", "CN_input", "CN_output",
         "CN_channels", "CN_type", "CN_status", "CN_version",
         "CN_ESPixelStick", "CN_ESP32", "CN_ESP8266"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testConstNameDefinitions);
    RUN_TEST(testConstNameHeaderContract);
    return UNITY_END();
}
