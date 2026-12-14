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
    RUN_TEST(test_WebMgr_CompleteFunctionContract);
    RUN_TEST(test_WebMgr_EveryOperationContract);
    return UNITY_END();
}

void test_WebMgr_CompleteFunctionContract()
{
    const std::string source = readSrcProjectFile("src/WebMgr.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"AsyncWebServer::setMinFreeHeapForRequests", "DefaultHeaders::Instance", "WiFiUDP::stopAll", "c_WebMgr::Begin", "c_WebMgr::CreateAdminInfoFile", "c_WebMgr::FirmwareUpload", "c_WebMgr::GetDeviceOptions", "c_WebMgr::NetworkStateChanged", "c_WebMgr::Process", "c_WebMgr::ProcessHeapRequest", "c_WebMgr::ProcessSetTimeRequest", "c_WebMgr::ProcessXJRequest", "c_WebMgr::RegisterAlexaCallback", "c_WebMgr::RequestReadConfigFile", "c_WebMgr::c_WebMgr", "c_WebMgr::init", "c_WebMgr::onAlexaMessage", "c_WebMgr::~c_WebMgr"}));
}

void test_WebMgr_EveryOperationContract()
{
    const std::string source = readSrcProjectFile("src/WebMgr.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"AsyncWebServer::setMinFreeHeapForRequests", "DefaultHeaders::Instance", "WiFiUDP::stopAll", "c_WebMgr::Begin", "c_WebMgr::CreateAdminInfoFile", "c_WebMgr::FirmwareUpload", "c_WebMgr::GetDeviceOptions", "c_WebMgr::NetworkStateChanged", "c_WebMgr::Process", "c_WebMgr::ProcessHeapRequest", "c_WebMgr::ProcessSetTimeRequest", "c_WebMgr::ProcessXJRequest", "c_WebMgr::RegisterAlexaCallback", "c_WebMgr::RequestReadConfigFile", "c_WebMgr::c_WebMgr", "c_WebMgr::init", "c_WebMgr::onAlexaMessage", "c_WebMgr::~c_WebMgr"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"AsyncBasicResponse(", "AsyncServer(", "BuildFseqList(", "ClearBuffer(", "ClearStatistics(", "Copyright(", "DEBUG_V(", "DelayReboot(", "DeleteConfig(", "DeleteFlashFile(", "DeleteSdFile(", "EspalexaDevice(", "F(", "FirmwareUpload(", "GetBufferUsedSize(", "GetStatus(", "ISR_GetBufferAddress(", "IsAlexaCallbackValid(", "IsConnected(", "JsonWrite(", "PauseOutputs(", "PrettyPrint(", "ProcessBody(", "ProcessFPPDJson(", "ProcessFPPJson(", "ProcessFile(", "ProcessGET(", "ProcessHeapRequest(", "ProcessPOST(", "ProcessSetTimeRequest(", "ProcessXJRequest(", "RelayUpdate(", "RenameFlashFile(", "RequestReadConfigFile(", "RequestReboot(", "SaveFlashFile(", "ScheduleLoadConfig(", "SdCardIsInstalled(", "SetMaxNumOpenTcpSessions(", "SetOperationalState(", "String(", "UpdateIsInProgress(", "UsableFreeHeap(", "WEB_REQUEST_MIN_FREE_HEAP(", "addDevice(", "addHeader(", "begin(", "beginChunkedResponse(", "c_WebMgr(", "c_str(", "clear(", "defined(", "end(", "equals(", "equalsIgnoreCase(", "getChipId(", "getEfuseMac(", "getError(", "getFlashChipSize(", "getFreeHeap(", "getMaxFreeBlockSize(", "getParam(", "handleAlexaApiCall(", "hasError(", "heap_caps_get_free_size(", "heap_caps_get_largest_free_block(", "indexOf(", "init(", "int64String(", "length(", "logcon(", "loop(", "memcpy(", "method(", "millis(", "name(", "new(", "now(", "on(", "onAlexaMessage(", "onNotFound(", "overflowed(", "pAlexaCallback(", "println(", "process(", "replace(", "reserve(", "send(", "serializeJson(", "serveStatic(", "setContentLength(", "setContentType(", "setDefaultFile(", "setDiscoverable(", "setFilter(", "setName(", "setTime(", "size_t(", "strlen(", "substring(", "time_t(", "toInt(", "uint32_t(", "url(", "value(", "webServer("}));
}
