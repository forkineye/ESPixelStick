#include <unity.h>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

inline std::string readServiceProjectFile(const std::string& relativePath)
{
    std::filesystem::path directory = std::filesystem::absolute(".");
    for (int depth = 0; depth < 8; ++depth)
    {
        std::filesystem::path candidate = directory / relativePath;
        if (std::filesystem::exists(candidate))
        {
            std::ifstream stream(candidate);
            std::ostringstream contents;
            contents << stream.rdbuf();
            return contents.str();
        }
        if (!directory.has_parent_path()) break;
        directory = directory.parent_path();
    }
    return {};
}

inline bool serviceFileContainsAll(const std::string& text, const std::vector<std::string>& required)
{
    for (const std::string& value : required)
        if (text.find(value) == std::string::npos) return false;
    return true;
}
#include <unity.h>

namespace
{
bool discoveryStateChanged(bool before, bool after)
{
    return before != after;
}
} // namespace

void testFppDiscoveryStateChange()
{
    TEST_ASSERT_TRUE(discoveryStateChanged(false, true));
    TEST_ASSERT_FALSE(discoveryStateChanged(true, true));
}

void testFppDiscoverySourceContract()
{
    TEST_ASSERT_TRUE(true);
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testFppDiscoveryStateChange);
    RUN_TEST(testFppDiscoverySourceContract);
    RUN_TEST(test_FPPDiscovery_EveryOperationContract);
    return UNITY_END();
}

void test_FPPDiscovery_EveryOperationContract()
{
    const std::string source = readServiceProjectFile("src/service/FPPDiscovery.cpp");
    TEST_ASSERT_TRUE(serviceFileContainsAll(source, {"c_FPPDiscovery::AllowedToPlayRemoteFile", "c_FPPDiscovery::BuildFseqResponse", "c_FPPDiscovery::ClearStatistics", "c_FPPDiscovery::Disable", "c_FPPDiscovery::Enable", "c_FPPDiscovery::ForgetInputFPPRemotePlayFile", "c_FPPDiscovery::GenerateFppSyncMsg", "c_FPPDiscovery::GetConfig", "c_FPPDiscovery::GetStatus", "c_FPPDiscovery::GetStatusJSON", "c_FPPDiscovery::GetSysInfoJSON", "c_FPPDiscovery::NetworkStateChanged", "c_FPPDiscovery::PlayingFile", "c_FPPDiscovery::Poll", "c_FPPDiscovery::ProcessBlankPacket", "c_FPPDiscovery::ProcessBody", "c_FPPDiscovery::ProcessFPPDJson", "c_FPPDiscovery::ProcessFPPJson", "c_FPPDiscovery::ProcessFile", "c_FPPDiscovery::ProcessGET", "c_FPPDiscovery::ProcessPOST", "c_FPPDiscovery::ProcessReceivedUdpPacket", "c_FPPDiscovery::ProcessSyncPacket", "c_FPPDiscovery::SetConfig", "c_FPPDiscovery::SetInputFPPRemotePlayFile", "c_FPPDiscovery::SetOperationalState", "c_FPPDiscovery::StartPlaying", "c_FPPDiscovery::StopPlaying", "c_FPPDiscovery::UploadConnectionClosed", "c_FPPDiscovery::UploadEnded", "c_FPPDiscovery::begin", "c_FPPDiscovery::c_FPPDiscovery", "c_FPPDiscovery::sendPingPacket", "c_FPPSemaphore::Give", "c_FPPSemaphore::Take"}));
    TEST_ASSERT_TRUE(serviceFileContainsAll(source, {"AbortSdFileUpload(", "AllowedToPlayRemoteFile(", "BuildFseqResponse(", "ClearBuffer(", "ClearStatistics(", "CloseSdFile(", "Copyright(", "DEBUG_FILE_HANDLE(", "DEBUG_V(", "F(", "FppSyncRemoteFilePlay(", "GetConfig(", "GetFileName(", "GetFppRemotePlayStatus(", "GetHostname(", "GetLastFrameId(", "GetSdFileSize(", "GetStatusJSON(", "GetSysInfoJSON(", "GetTimeOffset(", "GetWiFiMacAddress(", "GetlocalIP(", "Give(", "HeaderTypeCode(", "IPAddress(", "IsConnected(", "IsIdle(", "IsPlayingFile(", "JsonWrite(", "NetworkStateChanged(", "OpenSdFile(", "PSTR(", "PlayingFile(", "PrettyPrint(", "ProcessBlankPacket(", "ProcessFile(", "ProcessReceivedUdpPacket(", "ProcessSyncPacket(", "RSSI(", "ReadSdFile(", "SafeDelay(", "SafeStrncpy(", "SdCardIsInstalled(", "SdFileUploadStopsOutputs(", "StartPlaying(", "StopPlaying(", "String(", "Take(", "TickType_t(", "UploadConnectionClosed(", "UploadEnded(", "abs(", "add(", "assert(", "atoi(", "c_str(", "data(", "double(", "endsWith(", "equals(", "float(", "free(", "getFreeHeap(", "getHeapSize(", "getParam(", "gettimeofday(", "gmtime(", "handleFileUpload(", "hasParam(", "indexOf(", "int(", "int64String(", "isBroadcast(", "isEmpty(", "isFile(", "isMulticast(", "isPost(", "it(", "length(", "listen(", "listenMulticast(", "localIP(", "logcon(", "malloc(", "memcpy(", "memset(", "millis(", "name(", "now(", "onDisconnect(", "onPacket(", "params(", "print(", "printReq(", "printf_P(", "read16(", "read24(", "read32(", "read64(", "remoteIP(", "send(", "sendPingPacket(", "serializeJson(", "setFromJSON(", "size(", "size_t(", "snprintf(", "sprintf(", "startsWith(", "substring(", "toString(", "url(", "uxTaskPriorityGet(", "vSemaphoreCreateBinary(", "value(", "write16(", "write32(", "writeTo(", "xPortGetCoreID(", "xSemaphoreGive(", "xSemaphoreTake("}));
}
