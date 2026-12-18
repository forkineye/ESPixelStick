#include "input_file_test.hpp"

void testInputArtnet()
{
    const std::string header = readInputProjectFile("include/input/InputArtnet.hpp");
    const std::string source = readInputProjectFile("src/input/InputArtnet.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputArtnet", "onDmxFrame", "onDmxPoll", "SetBufferTranslation", "SetConfig"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputArtnet::Begin", "c_InputArtnet::GetConfig", "c_InputArtnet::GetStatus", "c_InputArtnet::onDmxFrame", "c_InputArtnet::onDmxPoll", "c_InputArtnet::SetBufferTranslation", "c_InputArtnet::SetConfig", "c_InputArtnet::NetworkStateChanged"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputArtnet); return UNITY_END(); }

void test_InputArtnet_CompleteFunctionContract()
{
    const std::string source = readInputProjectFile("src/input/InputArtnet.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputArtnet::Begin", "c_InputArtnet::ClearStatistics", "c_InputArtnet::GetConfig", "c_InputArtnet::GetStatus", "c_InputArtnet::NetworkStateChanged", "c_InputArtnet::SetBufferInfo", "c_InputArtnet::SetBufferTranslation", "c_InputArtnet::SetConfig", "c_InputArtnet::SetUpArtnet", "c_InputArtnet::c_InputArtnet", "c_InputArtnet::onDmxFrame", "c_InputArtnet::onDmxPoll", "c_InputArtnet::validateConfiguration", "c_InputArtnet::~c_InputArtnet"}));
}

void test_InputArtnet_EveryOperationContract()
{
    const std::string source = readInputProjectFile("src/input/InputArtnet.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputArtnet::Begin", "c_InputArtnet::ClearStatistics", "c_InputArtnet::GetConfig", "c_InputArtnet::GetStatus", "c_InputArtnet::NetworkStateChanged", "c_InputArtnet::SetBufferInfo", "c_InputArtnet::SetBufferTranslation", "c_InputArtnet::SetConfig", "c_InputArtnet::SetUpArtnet", "c_InputArtnet::c_InputArtnet", "c_InputArtnet::onDmxFrame", "c_InputArtnet::onDmxPoll", "c_InputArtnet::validateConfiguration", "c_InputArtnet::~c_InputArtnet"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"Artnet(", "Begin(", "Copyright(", "DEBUG_V(", "F(", "GetConfig(", "GetInputChannelId(", "IsConnected(", "JsonWrite(", "NetworkStateChanged(", "RestartBlankTimer(", "SetBufferTranslation(", "SetUpArtnet(", "String(", "WriteChannelData(", "begin(", "c_InputArtnet(", "c_InputCommon(", "getRemoteIP(", "logcon(", "memset(", "new(", "onDmxFrame(", "onDmxPoll(", "setArtDmxCallback(", "setArtPollCallback(", "setBroadcast(", "setFromJSON(", "toString(", "uint32_t(", "validateConfiguration("}));
}
