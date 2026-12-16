#include "input_file_test.hpp"

void testInputMQTT()
{
    const std::string header = readInputProjectFile("include/input/InputMQTT.h");
    const std::string source = readInputProjectFile("src/input/InputMQTT.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputMQTT", "onMqttConnect", "onMqttDisconnect", "onMqttMessage", "PlayFseq", "PlayEffect"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputMQTT::Begin", "c_InputMQTT::SetConfig", "c_InputMQTT::onMqttConnect", "c_InputMQTT::onMqttDisconnect", "c_InputMQTT::onMqttMessage", "c_InputMQTT::PlayFseq", "c_InputMQTT::PlayEffect", "c_InputMQTT::publishHA", "c_InputMQTT::publishState", "c_InputMQTT::NetworkStateChanged"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputMQTT); return UNITY_END(); }

void test_InputMQTT_CompleteFunctionContract()
{
    const std::string source = readInputProjectFile("src/input/InputMQTT.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputMQTT::Begin", "c_InputMQTT::ClearStatistics", "c_InputMQTT::GetConfig", "c_InputMQTT::GetEffectList", "c_InputMQTT::GetEngineConfig", "c_InputMQTT::GetStatus", "c_InputMQTT::NetworkStateChanged", "c_InputMQTT::PlayEffect", "c_InputMQTT::PlayFseq", "c_InputMQTT::Process", "c_InputMQTT::SetBufferInfo", "c_InputMQTT::SetConfig", "c_InputMQTT::StopPlayFileEngine", "c_InputMQTT::UpdateEffectConfiguration", "c_InputMQTT::c_InputMQTT", "c_InputMQTT::connectToMqtt", "c_InputMQTT::disconnectFromMqtt", "c_InputMQTT::onMqttConnect", "c_InputMQTT::onMqttDisconnect", "c_InputMQTT::onMqttMessage", "c_InputMQTT::onNetworkConnect", "c_InputMQTT::onNetworkDisconnect", "c_InputMQTT::publishHA", "c_InputMQTT::publishState", "c_InputMQTT::validateConfiguration", "c_InputMQTT::~c_InputMQTT", "std::bind"}));
}

void test_InputMQTT_EveryOperationContract()
{
    const std::string source = readInputProjectFile("src/input/InputMQTT.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputMQTT::Begin", "c_InputMQTT::ClearStatistics", "c_InputMQTT::GetConfig", "c_InputMQTT::GetEffectList", "c_InputMQTT::GetEngineConfig", "c_InputMQTT::GetStatus", "c_InputMQTT::NetworkStateChanged", "c_InputMQTT::PlayEffect", "c_InputMQTT::PlayFseq", "c_InputMQTT::Process", "c_InputMQTT::SetBufferInfo", "c_InputMQTT::SetConfig", "c_InputMQTT::StopPlayFileEngine", "c_InputMQTT::UpdateEffectConfiguration", "c_InputMQTT::c_InputMQTT", "c_InputMQTT::connectToMqtt", "c_InputMQTT::disconnectFromMqtt", "c_InputMQTT::onMqttConnect", "c_InputMQTT::onMqttDisconnect", "c_InputMQTT::onMqttMessage", "c_InputMQTT::onNetworkConnect", "c_InputMQTT::onNetworkDisconnect", "c_InputMQTT::publishHA", "c_InputMQTT::publishState", "c_InputMQTT::validateConfiguration", "c_InputMQTT::~c_InputMQTT", "std::bind"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"Begin(", "Copyright(", "DEBUG_V(", "F(", "GetConfig(", "GetEffectList(", "GetEngineConfig(", "GetFileName(", "GetHostname(", "GetInputChannelId(", "GetMqttConfig(", "GetMqttEffectList(", "GetNetworkState(", "IsConnected(", "JsonWrite(", "NetworkStateChanged(", "PlayEffect(", "PlayFseq(", "Poll(", "Process(", "RequestReboot(", "SetBufferInfo(", "SetMqttConfig(", "SetOperationalState(", "Start(", "StopPlayFileEngine(", "String(", "UpdateEffectConfiguration(", "add(", "c_InputCommon(", "c_InputEffectEngine(", "c_InputFPPRemotePlayFile(", "c_InputFPPRemotePlayList(", "c_InputMQTT(", "c_str(", "connect(", "connectToMqtt(", "deleteEffectsEngine(", "deletePlayFileEngine(", "deserializeJson(", "detach(", "disconnect(", "disconnectFromMqtt(", "endsWith(", "equals(", "equalsIgnoreCase(", "getChipId(", "getEfuseMac(", "int64String(", "length(", "logcon(", "macAddress(", "new(", "onConnect(", "onDisconnect(", "onMessage(", "onNetworkConnect(", "once(", "publish(", "publishAttributes(", "publishHA(", "publishState(", "serializeJson(", "setCleanSession(", "setCredentials(", "setFromJSON(", "setServer(", "setWill(", "static_assert(", "subscribe(", "uint32_t(", "uint8_t(", "unsubscribe(", "validateConfiguration("}));
}
