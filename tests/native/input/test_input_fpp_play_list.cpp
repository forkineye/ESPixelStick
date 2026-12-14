#include "input_file_test.hpp"

void testInputFPPPlayList()
{
    const std::string header = readInputProjectFile("include/input/InputFPPRemotePlayList.hpp");
    const std::string source = readInputProjectFile("src/input/InputFPPRemotePlayList.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputFPPRemotePlayList", "ProcessPlayListEntry", "Start", "Stop", "Sync", "Poll", "GetStatus", "ClearStatistics"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputFPPRemotePlayList::Start", "c_InputFPPRemotePlayList::Stop", "c_InputFPPRemotePlayList::Sync", "c_InputFPPRemotePlayList::Poll", "c_InputFPPRemotePlayList::GetStatus", "c_InputFPPRemotePlayList::ClearStatistics", "c_InputFPPRemotePlayList::ProcessPlayListEntry"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputFPPPlayList); return UNITY_END(); }
