#include "input_file_test.hpp"

void testInputFPPPlayItem()
{
    const std::string header = readInputProjectFile("include/input/InputFPPRemotePlayItem.hpp");
    const std::string source = readInputProjectFile("src/input/InputFPPRemotePlayItem.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputFPPRemotePlayItem", "virtual bool Poll", "virtual void Start", "virtual void Stop", "virtual void Sync", "virtual void GetStatus", "virtual bool IsIdle"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputFPPRemotePlayItem::c_InputFPPRemotePlayItem", "c_InputFPPRemotePlayItem::~c_InputFPPRemotePlayItem", "c_InputFPPRemotePlayItem::ClearFileNames"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputFPPPlayItem); return UNITY_END(); }
