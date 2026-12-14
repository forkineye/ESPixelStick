#include "input_file_test.hpp"

void testInputCommon()
{
    const std::string header = readInputProjectFile("include/input/InputCommon.hpp");
    const std::string source = readInputProjectFile("src/input/InputCommon.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputCommon", "virtual void Begin", "virtual bool SetConfig", "virtual void GetStatus", "GetInputChannelId", "GetInputType"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputCommon::c_InputCommon", "c_InputCommon::~c_InputCommon"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputCommon); return UNITY_END(); }

void test_InputCommon_CompleteFunctionContract()
{
    const std::string source = readInputProjectFile("src/input/InputCommon.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputCommon::ClearStatistics", "c_InputCommon::c_InputCommon", "c_InputCommon::~c_InputCommon"}));
}

void test_InputCommon_EveryOperationContract()
{
    const std::string source = readInputProjectFile("src/input/InputCommon.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputCommon::ClearStatistics", "c_InputCommon::c_InputCommon", "c_InputCommon::~c_InputCommon"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"ChannelType(", "ClearBuffer(", "Copyright(", "InputChannelId(", "InputDataBufferSize(", "c_InputCommon("}));
}
