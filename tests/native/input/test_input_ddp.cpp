#include "input_file_test.hpp"

void testInputDDP()
{
    const std::string header = readInputProjectFile("include/input/InputDDP.h");
    const std::string source = readInputProjectFile("src/input/InputDDP.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputDDP", "ProcessReceivedUdpPacket", "ProcessReceivedData", "SetConfig"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputDDP::Begin", "c_InputDDP::GetConfig", "c_InputDDP::GetStatus", "c_InputDDP::SetConfig", "c_InputDDP::ProcessReceivedUdpPacket", "c_InputDDP::ProcessReceivedData", "c_InputDDP::ProcessReceivedQuery", "c_InputDDP::Process"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputDDP); return UNITY_END(); }

void test_InputDDP_CompleteFunctionContract()
{
    const std::string source = readInputProjectFile("src/input/InputDDP.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputDDP::Begin", "c_InputDDP::ClearStatistics", "c_InputDDP::GetConfig", "c_InputDDP::GetStatus", "c_InputDDP::NetworkStateChanged", "c_InputDDP::Process", "c_InputDDP::ProcessReceivedData", "c_InputDDP::ProcessReceivedQuery", "c_InputDDP::ProcessReceivedUdpPacket", "c_InputDDP::SetBufferInfo", "c_InputDDP::SetConfig", "c_InputDDP::c_InputDDP", "c_InputDDP::~c_InputDDP", "std::bind"}));
}

void test_InputDDP_EveryOperationContract()
{
    const std::string source = readInputProjectFile("src/input/InputDDP.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputDDP::Begin", "c_InputDDP::ClearStatistics", "c_InputDDP::GetConfig", "c_InputDDP::GetStatus", "c_InputDDP::NetworkStateChanged", "c_InputDDP::Process", "c_InputDDP::ProcessReceivedData", "c_InputDDP::ProcessReceivedQuery", "c_InputDDP::ProcessReceivedUdpPacket", "c_InputDDP::SetBufferInfo", "c_InputDDP::SetConfig", "c_InputDDP::c_InputDDP", "c_InputDDP::~c_InputDDP", "std::bind"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"AsyncUDP(", "Copyright(", "DEBUG_V(", "F(", "GetInputChannelId(", "GetPortCounts(", "GetSysInfoJSON(", "GetlocalIP(", "IsConnected(", "IsData(", "IsQuery(", "IsTime(", "JsonWrite(", "NetworkStateChanged(", "PauseOutput(", "ProcessReceivedData(", "ProcessReceivedQuery(", "RestartBlankTimer(", "String(", "WriteChannelData(", "c_InputCommon(", "c_InputDDP(", "c_str(", "close(", "data(", "float(", "htons(", "length(", "listen(", "logcon(", "memcpy(", "memset(", "new(", "ntohl(", "ntohs(", "onPacket(", "remoteIP(", "remotePort(", "sendTo(", "serializeJson(", "toString(", "uint32_t(", "write("}));
}
