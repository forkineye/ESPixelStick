#include "input_file_test.hpp"

void testInputArtnet()
{
    const std::string header = readInputProjectFile("include/input/InputArtnet.hpp");
    const std::string source = readInputProjectFile("src/input/InputArtnet.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputArtnet", "onDmxFrame", "onDmxPoll", "SetBufferTranslation", "SetConfig"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputArtnet::Begin", "c_InputArtnet::GetConfig", "c_InputArtnet::GetStatus", "c_InputArtnet::onDmxFrame", "c_InputArtnet::onDmxPoll", "c_InputArtnet::SetBufferTranslation", "c_InputArtnet::SetConfig", "c_InputArtnet::NetworkStateChanged"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputArtnet); return UNITY_END(); }
