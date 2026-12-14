#include "input_file_test.hpp"

void testInputDDP()
{
    const std::string header = readInputProjectFile("include/input/InputDDP.h");
    const std::string source = readInputProjectFile("src/input/InputDDP.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputDDP", "ProcessReceivedUdpPacket", "ProcessReceivedData", "SetConfig"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputDDP::Begin", "c_InputDDP::GetConfig", "c_InputDDP::GetStatus", "c_InputDDP::SetConfig", "c_InputDDP::ProcessReceivedUdpPacket", "c_InputDDP::ProcessReceivedData", "c_InputDDP::ProcessReceivedQuery", "c_InputDDP::Process"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputDDP); return UNITY_END(); }
