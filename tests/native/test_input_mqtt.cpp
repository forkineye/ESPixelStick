#include "input_file_test.hpp"

void testInputMQTT()
{
    const std::string header = readInputProjectFile("include/input/InputMQTT.h");
    const std::string source = readInputProjectFile("src/input/InputMQTT.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputMQTT", "onMqttConnect", "onMqttDisconnect", "onMqttMessage", "PlayFseq", "PlayEffect"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputMQTT::Begin", "c_InputMQTT::SetConfig", "c_InputMQTT::onMqttConnect", "c_InputMQTT::onMqttDisconnect", "c_InputMQTT::onMqttMessage", "c_InputMQTT::PlayFseq", "c_InputMQTT::PlayEffect", "c_InputMQTT::publishHA", "c_InputMQTT::publishState", "c_InputMQTT::NetworkStateChanged"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputMQTT); return UNITY_END(); }
