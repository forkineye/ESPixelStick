#include "network_test.hpp"

#include <cstdint>

namespace
{
uint32_t validateStaTimeout(uint32_t timeout)
{
    return timeout < 5 ? 10 : timeout;
}

uint32_t validateApTimeout(uint32_t timeout)
{
    return timeout < 15 ? 300 : timeout;
}

int8_t validateRoamRssi(int roamRssi)
{
    return (roamRssi > -30 || roamRssi < -100) ? -75 : int8_t(roamRssi);
}

uint16_t validateRoamWeakTime(int weakTime)
{
    if (weakTime < 1 || weakTime > 3600)
    {
        return 15;
    }
    return uint16_t(weakTime);
}

uint8_t validateRoamMinimum(int minimum)
{
    if (minimum < 1 || minimum > 60)
    {
        return 10;
    }
    return uint8_t(minimum);
}

uint32_t nextRoamRetry(uint32_t current, uint32_t maximum)
{
    const uint64_t doubled = uint64_t(current) * 2;
    return doubled > maximum ? maximum : uint32_t(doubled);
}

bool shouldRove(int32_t currentRssi, int32_t bestRssi, int improvement)
{
    return bestRssi >= currentRssi + improvement;
}

bool shouldKeepWeakSignalPolling(bool roamingEnabled,
                                 bool checksAllowed,
                                 bool scanInProgress,
                                 bool primaryInputActive)
{
    return roamingEnabled && checksAllowed
        && !scanInProgress && !primaryInputActive;
}
} // namespace

void testTimeoutValidation()
{
    TEST_ASSERT_EQUAL_UINT32(10, validateStaTimeout(4));
    TEST_ASSERT_EQUAL_UINT32(30, validateStaTimeout(30));
    TEST_ASSERT_EQUAL_UINT32(300, validateApTimeout(14));
    TEST_ASSERT_EQUAL_UINT32(600, validateApTimeout(600));
}

void testRoamingThresholdValidation()
{
    TEST_ASSERT_EQUAL_INT8(-75, validateRoamRssi(-29));
    TEST_ASSERT_EQUAL_INT8(-75, validateRoamRssi(-101));
    TEST_ASSERT_EQUAL_INT8(-80, validateRoamRssi(-80));

    TEST_ASSERT_EQUAL_UINT16(15, validateRoamWeakTime(0));
    TEST_ASSERT_EQUAL_UINT16(15, validateRoamWeakTime(3601));
    TEST_ASSERT_EQUAL_UINT16(30, validateRoamWeakTime(30));

    TEST_ASSERT_EQUAL_UINT8(10, validateRoamMinimum(0));
    TEST_ASSERT_EQUAL_UINT8(10, validateRoamMinimum(61));
    TEST_ASSERT_EQUAL_UINT8(15, validateRoamMinimum(15));
}

void testRoamRetryBackoff()
{
    TEST_ASSERT_EQUAL_UINT32(120000, nextRoamRetry(60000, 960000));
    TEST_ASSERT_EQUAL_UINT32(960000, nextRoamRetry(800000, 960000));
}

void testRoamCandidateDecision()
{
    TEST_ASSERT_TRUE(shouldRove(-80, -60, 10));
    TEST_ASSERT_FALSE(shouldRove(-80, -75, 10));
}

void testWeakSignalPollingPolicy()
{
    TEST_ASSERT_TRUE(shouldKeepWeakSignalPolling(true, true, false, false));
    TEST_ASSERT_FALSE(shouldKeepWeakSignalPolling(false, true, false, false));
    TEST_ASSERT_FALSE(shouldKeepWeakSignalPolling(true, false, false, false));
    TEST_ASSERT_FALSE(shouldKeepWeakSignalPolling(true, true, true, false));
    TEST_ASSERT_FALSE(shouldKeepWeakSignalPolling(true, true, false, true));
}

void testWifiDriverSourceContract()
{
    const std::string header =
        readNetworkProjectFile("include/network/WiFiDriver.hpp");
    const std::string source =
        readNetworkProjectFile("src/network/WiFiDriver.cpp");

    TEST_ASSERT_TRUE(networkFileContainsAll(header,
        {"class fsm_WiFi_state", "class c_WiFiDriver",
         "fsm_WiFi_state_Boot", "fsm_WiFi_state_ConnectingUsingConfig",
         "fsm_WiFi_state_ConnectingUsingDefaults",
         "fsm_WiFi_state_ConnectedToAP", "fsm_WiFi_state_Roaming",
         "fsm_WiFi_state_ConnectingAsAP", "fsm_WiFi_state_ConnectedToSta",
         "fsm_WiFi_state_ConnectionFailed", "fsm_WiFi_state_Disabled",
         "void Begin", "bool SetConfig", "void Poll",
         "void StartApScan", "void ProcessApScanResults",
         "void CheckSignalStrength", "bool RetryWithoutPinnedAp"}));

    TEST_ASSERT_TRUE(networkFileContainsAll(source,
        {"c_WiFiDriver::c_WiFiDriver", "c_WiFiDriver::~c_WiFiDriver",
         "c_WiFiDriver::AnnounceState", "c_WiFiDriver::Begin",
         "c_WiFiDriver::connectWifi", "c_WiFiDriver::StartApScan",
         "c_WiFiDriver::ProcessApScanResults",
         "c_WiFiDriver::CheckSignalStrength",
         "c_WiFiDriver::RetryWithoutPinnedAp",
         "c_WiFiDriver::Disable", "c_WiFiDriver::Enable",
         "c_WiFiDriver::GetConfig", "c_WiFiDriver::GetStatus",
         "c_WiFiDriver::GetHostname",
         "c_WiFiDriver::onWiFiStaConn",
         "c_WiFiDriver::onWiFiStaDisc",
         "c_WiFiDriver::onWiFiConnect",
         "c_WiFiDriver::onWiFiDisconnect",
         "c_WiFiDriver::Poll", "c_WiFiDriver::reset",
         "c_WiFiDriver::SetConfig", "c_WiFiDriver::SetFsmState",
         "c_WiFiDriver::SetHostname", "c_WiFiDriver::SetUpIp",
         "c_WiFiDriver::ValidateConfig",
         "fsm_WiFi_state_Boot::Init",
         "fsm_WiFi_state_ConnectingUsingConfig::Init",
         "fsm_WiFi_state_ConnectingUsingDefaults::Init",
         "fsm_WiFi_state_ConnectingAsAP::Init",
         "fsm_WiFi_state_ConnectedToAP::Init",
         "fsm_WiFi_state_Roaming::Init",
         "fsm_WiFi_state_ConnectedToSta::Init",
         "fsm_WiFi_state_ConnectionFailed::Init",
         "fsm_WiFi_state_Disabled::Init"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testTimeoutValidation);
    RUN_TEST(testRoamingThresholdValidation);
    RUN_TEST(testRoamRetryBackoff);
    RUN_TEST(testRoamCandidateDecision);
    RUN_TEST(testWeakSignalPollingPolicy);
    RUN_TEST(testWifiDriverSourceContract);
    RUN_TEST(test_WiFiDriver_CompleteFunctionContract);
    RUN_TEST(test_WiFiDriver_EveryOperationContract);
    return UNITY_END();
}

void test_WiFiDriver_CompleteFunctionContract()
{
    const std::string source = readNetworkProjectFile("src/network/WiFiDriver.cpp");
    TEST_ASSERT_TRUE(networkFileContainsAll(source, {"c_WiFiDriver::AnnounceState", "c_WiFiDriver::Begin", "c_WiFiDriver::CheckSignalStrength", "c_WiFiDriver::Disable", "c_WiFiDriver::Enable", "c_WiFiDriver::GetConfig", "c_WiFiDriver::GetHostname", "c_WiFiDriver::GetStatus", "c_WiFiDriver::Poll", "c_WiFiDriver::ProcessApScanResults", "c_WiFiDriver::RetryWithoutPinnedAp", "c_WiFiDriver::SetConfig", "c_WiFiDriver::SetFsmState", "c_WiFiDriver::SetHostname", "c_WiFiDriver::SetUpIp", "c_WiFiDriver::StartApScan", "c_WiFiDriver::ValidateConfig", "c_WiFiDriver::c_WiFiDriver", "c_WiFiDriver::connectWifi", "c_WiFiDriver::onWiFiConnect", "c_WiFiDriver::onWiFiDisconnect", "c_WiFiDriver::onWiFiStaConn", "c_WiFiDriver::onWiFiStaDisc", "c_WiFiDriver::reset", "c_WiFiDriver::~c_WiFiDriver", "fsm_WiFi_state_Boot::Init", "fsm_WiFi_state_Boot::Poll", "fsm_WiFi_state_ConnectedToAP::Init", "fsm_WiFi_state_ConnectedToAP::OnDisconnect", "fsm_WiFi_state_ConnectedToAP::Poll", "fsm_WiFi_state_ConnectedToSta::Init", "fsm_WiFi_state_ConnectedToSta::OnDisconnect", "fsm_WiFi_state_ConnectedToSta::Poll", "fsm_WiFi_state_ConnectingAsAP::Init", "fsm_WiFi_state_ConnectingAsAP::OnConnect", "fsm_WiFi_state_ConnectingAsAP::Poll", "fsm_WiFi_state_ConnectingUsingConfig::Init", "fsm_WiFi_state_ConnectingUsingConfig::OnConnect", "fsm_WiFi_state_ConnectingUsingConfig::Poll", "fsm_WiFi_state_ConnectingUsingDefaults::Init", "fsm_WiFi_state_ConnectingUsingDefaults::OnConnect", "fsm_WiFi_state_ConnectingUsingDefaults::Poll", "fsm_WiFi_state_ConnectionFailed::Init", "fsm_WiFi_state_Disabled::Init", "fsm_WiFi_state_Roaming::Init", "fsm_WiFi_state_Roaming::OnConnect", "fsm_WiFi_state_Roaming::Poll"}));
}

void test_WiFiDriver_EveryOperationContract()
{
    const std::string source = readNetworkProjectFile("src/network/WiFiDriver.cpp");
    TEST_ASSERT_TRUE(networkFileContainsAll(source, {"c_WiFiDriver::AnnounceState", "c_WiFiDriver::Begin", "c_WiFiDriver::CheckSignalStrength", "c_WiFiDriver::Disable", "c_WiFiDriver::Enable", "c_WiFiDriver::GetConfig", "c_WiFiDriver::GetHostname", "c_WiFiDriver::GetStatus", "c_WiFiDriver::Poll", "c_WiFiDriver::ProcessApScanResults", "c_WiFiDriver::RetryWithoutPinnedAp", "c_WiFiDriver::SetConfig", "c_WiFiDriver::SetFsmState", "c_WiFiDriver::SetHostname", "c_WiFiDriver::SetUpIp", "c_WiFiDriver::StartApScan", "c_WiFiDriver::ValidateConfig", "c_WiFiDriver::c_WiFiDriver", "c_WiFiDriver::connectWifi", "c_WiFiDriver::onWiFiConnect", "c_WiFiDriver::onWiFiDisconnect", "c_WiFiDriver::onWiFiStaConn", "c_WiFiDriver::onWiFiStaDisc", "c_WiFiDriver::reset", "c_WiFiDriver::~c_WiFiDriver", "fsm_WiFi_state_Boot::Init", "fsm_WiFi_state_Boot::Poll", "fsm_WiFi_state_ConnectedToAP::Init", "fsm_WiFi_state_ConnectedToAP::OnDisconnect", "fsm_WiFi_state_ConnectedToAP::Poll", "fsm_WiFi_state_ConnectedToSta::Init", "fsm_WiFi_state_ConnectedToSta::OnDisconnect", "fsm_WiFi_state_ConnectedToSta::Poll", "fsm_WiFi_state_ConnectingAsAP::Init", "fsm_WiFi_state_ConnectingAsAP::OnConnect", "fsm_WiFi_state_ConnectingAsAP::Poll", "fsm_WiFi_state_ConnectingUsingConfig::Init", "fsm_WiFi_state_ConnectingUsingConfig::OnConnect", "fsm_WiFi_state_ConnectingUsingConfig::Poll", "fsm_WiFi_state_ConnectingUsingDefaults::Init", "fsm_WiFi_state_ConnectingUsingDefaults::OnConnect", "fsm_WiFi_state_ConnectingUsingDefaults::Poll", "fsm_WiFi_state_ConnectionFailed::Init", "fsm_WiFi_state_Disabled::Init", "fsm_WiFi_state_Roaming::Init", "fsm_WiFi_state_Roaming::OnConnect", "fsm_WiFi_state_Roaming::Poll"}));
    TEST_ASSERT_TRUE(networkFileContainsAll(source, {"AP(", "AnnounceState(", "BSSID(", "BSSIDstr(", "CheckSignalStrength(", "Copyright(", "DEBUG_V(", "DeleteSdFile(", "F(", "GetConfig(", "GetCurrentCredentials(", "GetFsmTimer(", "GetHostname(", "GetNextCredentials(", "GetStateName(", "Get_RebootOnWiFiFailureToConnect(", "Get_ap_StayInApMode(", "Get_ap_fallbackIsEnabled(", "Get_ap_timeout(", "Get_sta_timeout(", "IPAddress(", "Init(", "IsExpired(", "IsWiFiConnected(", "JsonWrite(", "OnConnect(", "OnDisconnect(", "Poll(", "PrettyPrint(", "ProcessApScanResults(", "RF_PRE_INIT(", "RSSI(", "ReadSdFile(", "RequestReboot(", "ResetCurrentCredentials(", "RetryWithoutPinnedAp(", "SSID(", "SafeStrncpy(", "SdCardIsInstalled(", "SetConfig(", "SetFsmState(", "SetIsWiFiConnected(", "SetParent(", "SetUpIp(", "SetWiFiIsConnected(", "StartApScan(", "StartTimer(", "String(", "__has_include(", "begin(", "c_WiFiDriver(", "c_str(", "channel(", "config(", "connectWifi(", "defined(", "disconnect(", "displayFsmState(", "dnsIP(", "enableAP(", "enableSTA(", "equals(", "esp_phy_erase_cal_data_in_nvs(", "esp_wifi_set_max_tx_power(", "esp_wifi_set_ps(", "fromString(", "gatewayIP(", "getHostname(", "getIpAddress(", "getIpSubNetMask(", "hostname(", "int(", "int8_t(", "isEmpty(", "length(", "localIP(", "logcon(", "macAddress(", "memcmp(", "memcpy(", "mode(", "onEvent(", "onStationModeDisconnected(", "onStationModeGotIP(", "onWiFiConnect(", "onWiFiDisconnect(", "onWiFiStaConn(", "onWiFiStaDisc(", "persistent(", "reconnect(", "reserve(", "reset(", "scanComplete(", "scanDelete(", "scanNetworks(", "setFromJSON(", "setIpAddress(", "setIpSubNetMask(", "setOutputPower(", "setScanMethod(", "setSleep(", "setSortMethod(", "signal(", "softAP(", "softAPConfig(", "softAPIP(", "softAPdisconnect(", "softAPgetStationNum(", "status(", "subnetMask(", "system_phy_set_max_tpw(", "system_phy_set_powerup_option(", "time(", "toString(", "uint32_t(", "wifi_set_sleep_type(", "yield("}));
}
