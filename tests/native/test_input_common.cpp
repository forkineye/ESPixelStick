#include "input_file_test.hpp"

void testInputCommon()
{
    const std::string header = readInputProjectFile("include/input/InputCommon.hpp");
    const std::string source = readInputProjectFile("src/input/InputCommon.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputCommon", "virtual void Begin", "virtual bool SetConfig", "virtual void GetStatus", "GetInputChannelId", "GetInputType"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputCommon::c_InputCommon", "c_InputCommon::~c_InputCommon"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputCommon); return UNITY_END(); }
