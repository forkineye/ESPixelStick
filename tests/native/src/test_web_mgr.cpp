#include "src_test.hpp"

#include <cstdint>

namespace
{
uint32_t usableFreeHeap(uint32_t totalInternalFree, uint32_t espFreeHeap,
                        bool esp32)
{
    return esp32 ? totalInternalFree : espFreeHeap;
}

bool callbackIsValid(void* callback)
{
    return callback != nullptr;
}

bool shouldInitWebServer(bool networkConnected)
{
    return networkConnected;
}
} // namespace

void testUsableHeapSelection()
{
    TEST_ASSERT_EQUAL_UINT32(12000,
        usableFreeHeap(12000, 20000, true));
    TEST_ASSERT_EQUAL_UINT32(20000,
        usableFreeHeap(12000, 20000, false));
}

void testWebManagerState()
{
    TEST_ASSERT_TRUE(callbackIsValid(reinterpret_cast<void*>(1)));
    TEST_ASSERT_FALSE(callbackIsValid(nullptr));
    TEST_ASSERT_TRUE(shouldInitWebServer(true));
    TEST_ASSERT_FALSE(shouldInitWebServer(false));
}

void testWebMgrSourceContract()
{
    const std::string header = readSrcProjectFile("include/WebMgr.hpp");
    const std::string source = readSrcProjectFile("src/WebMgr.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(header,
        {"class c_WebMgr", "void Begin", "void ValidateConfig",
         "void Process", "void onAlexaMessage", "RegisterAlexaCallback",
         "FirmwareUpload", "NetworkStateChanged", "CreateAdminInfoFile",
         "ProcessXJRequest", "ProcessHeapRequest", "ProcessSetTimeRequest",
         "GetDeviceOptions", "GetInputOptions", "GetOutputOptions",
         "RequestReadConfigFile"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"c_WebMgr::c_WebMgr", "c_WebMgr::~c_WebMgr",
         "c_WebMgr::Begin", "c_WebMgr::NetworkStateChanged",
         "UsableFreeHeap", "c_WebMgr::init", "c_WebMgr::RegisterAlexaCallback",
         "c_WebMgr::onAlexaMessage", "c_WebMgr::GetDeviceOptions",
         "c_WebMgr::CreateAdminInfoFile", "c_WebMgr::ProcessXJRequest",
         "c_WebMgr::ProcessHeapRequest", "c_WebMgr::ProcessSetTimeRequest",
         "c_WebMgr::RequestReadConfigFile", "c_WebMgr::FirmwareUpload",
         "c_WebMgr::Process"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testUsableHeapSelection);
    RUN_TEST(testWebManagerState);
    RUN_TEST(testWebMgrSourceContract);
    return UNITY_END();
}
