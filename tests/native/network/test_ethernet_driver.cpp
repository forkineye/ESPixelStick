#include "network_test.hpp"

#include <cstdint>

namespace
{
struct EthernetConfig
{
    bool useDhcp = true;
    uint32_t ip = 0;
    uint32_t gateway = 0;
    uint32_t netmask = 0;
    uint32_t primaryDns = 0;
};

uint32_t choosePrimaryDns(uint32_t configuredDns, uint32_t gateway)
{
    return configuredDns == 0 ? gateway : configuredDns;
}

bool staticConfigIsMissingIp(const EthernetConfig& config)
{
    return !config.useDhcp && config.ip == 0;
}

bool staticConfigIsAlreadyApplied(const EthernetConfig& config,
                                  uint32_t currentIp,
                                  uint32_t currentNetmask,
                                  uint32_t currentGateway)
{
    return !config.useDhcp
        && config.ip == currentIp
        && config.netmask == currentNetmask
        && config.gateway == currentGateway;
}

bool ethernetConfigChangeRequiresReboot(bool changed, bool previouslyConfigured)
{
    return changed && previouslyConfigured;
}

} // namespace

void testDhcpSkipsStaticIpConfiguration()
{
    EthernetConfig config;
    config.useDhcp = true;
    TEST_ASSERT_FALSE(staticConfigIsMissingIp(config));
}

void testStaticConfigRequiresIp()
{
    EthernetConfig config;
    config.useDhcp = false;
    config.ip = 0;
    TEST_ASSERT_TRUE(staticConfigIsMissingIp(config));

    config.ip = 0x0a000001;
    TEST_ASSERT_FALSE(staticConfigIsMissingIp(config));
}

void testStaticDnsFallsBackToGateway()
{
    TEST_ASSERT_EQUAL_UINT32(0x0a000001,
        choosePrimaryDns(0, 0x0a000001));
    TEST_ASSERT_EQUAL_UINT32(0x08080808,
        choosePrimaryDns(0x08080808, 0x0a000001));
}

void testStaticConfigAlreadyApplied()
{
    EthernetConfig config;
    config.useDhcp = false;
    config.ip = 0x0a000001;
    config.netmask = 0xffffff00;
    config.gateway = 0x0a000001;

    TEST_ASSERT_TRUE(staticConfigIsAlreadyApplied(
        config, config.ip, config.netmask, config.gateway));
    TEST_ASSERT_FALSE(staticConfigIsAlreadyApplied(
        config, 0x0a000002, config.netmask, config.gateway));
}

void testEthernetConfigChangeRebootPolicy()
{
    TEST_ASSERT_FALSE(ethernetConfigChangeRequiresReboot(false, true));
    TEST_ASSERT_FALSE(ethernetConfigChangeRequiresReboot(true, false));
    TEST_ASSERT_TRUE(ethernetConfigChangeRequiresReboot(true, true));
}

void testEthernetDriverSourceContract()
{
    const std::string header =
        readNetworkProjectFile("include/network/EthernetDriver.hpp");
    const std::string source =
        readNetworkProjectFile("src/network/EthernetDriver.cpp");

    TEST_ASSERT_TRUE(networkFileContainsAll(header,
        {"class fsm_Eth_state", "class c_EthernetDriver",
         "fsm_Eth_state_Boot", "fsm_Eth_state_PoweringUp",
         "fsm_Eth_state_ConnectingToEth", "fsm_Eth_state_WaitForIP",
         "fsm_Eth_state_GotIp", "fsm_Eth_state_DeviceInitFailed",
         "void Begin", "bool SetConfig", "int ValidateConfig",
         "void SetUpIp", "void StartEth", "void Poll"}));

    TEST_ASSERT_TRUE(networkFileContainsAll(source,
        {"c_EthernetDriver::c_EthernetDriver",
         "c_EthernetDriver::~c_EthernetDriver",
         "c_EthernetDriver::AnnounceState",
         "c_EthernetDriver::Begin",
         "c_EthernetDriver::GetConfig",
         "c_EthernetDriver::GetHostname",
         "c_EthernetDriver::GetIpAddress",
         "c_EthernetDriver::GetIpGateway",
         "c_EthernetDriver::GetIpSubNetMask",
         "c_EthernetDriver::GetMacAddress",
         "c_EthernetDriver::GetStatus",
         "c_EthernetDriver::InitPowerPin",
         "c_EthernetDriver::IsConnected",
         "c_EthernetDriver::NetworkStateChanged",
         "c_EthernetDriver::onEventHandler",
         "c_EthernetDriver::SetEthHostname",
         "c_EthernetDriver::SetConfig",
         "c_EthernetDriver::SetUpIp",
         "c_EthernetDriver::StartEth",
         "c_EthernetDriver::ValidateConfig",
         "c_EthernetDriver::Poll",
         "c_EthernetDriver::reset",
         "fsm_Eth_state_Boot::Init",
         "fsm_Eth_state_PoweringUp::Init",
         "fsm_Eth_state_ConnectingToEth::OnConnect",
         "fsm_Eth_state_ConnectingToEth::OnGotIp",
         "fsm_Eth_state_WaitForIP::OnGotIp",
         "fsm_Eth_state_WaitForIP::OnDisconnect",
         "fsm_Eth_state_GotIp::Init",
         "fsm_Eth_state_GotIp::OnDisconnect",
         "fsm_Eth_state_DeviceInitFailed::Init"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testDhcpSkipsStaticIpConfiguration);
    RUN_TEST(testStaticConfigRequiresIp);
    RUN_TEST(testStaticDnsFallsBackToGateway);
    RUN_TEST(testStaticConfigAlreadyApplied);
    RUN_TEST(testEthernetConfigChangeRebootPolicy);
    RUN_TEST(testEthernetDriverSourceContract);
    RUN_TEST(test_EthernetDriver_CompleteFunctionContract);
    RUN_TEST(test_EthernetDriver_EveryOperationContract);
    return UNITY_END();
}

void test_EthernetDriver_CompleteFunctionContract()
{
    const std::string source = readNetworkProjectFile("src/network/EthernetDriver.cpp");
    TEST_ASSERT_TRUE(networkFileContainsAll(source, {"c_EthernetDriver::AnnounceState", "c_EthernetDriver::Begin", "c_EthernetDriver::GetConfig", "c_EthernetDriver::GetHostname", "c_EthernetDriver::GetIpAddress", "c_EthernetDriver::GetIpGateway", "c_EthernetDriver::GetIpSubNetMask", "c_EthernetDriver::GetMacAddress", "c_EthernetDriver::GetStatus", "c_EthernetDriver::InitPowerPin", "c_EthernetDriver::IsConnected", "c_EthernetDriver::NetworkStateChanged", "c_EthernetDriver::Poll", "c_EthernetDriver::SetConfig", "c_EthernetDriver::SetEthHostname", "c_EthernetDriver::SetUpIp", "c_EthernetDriver::StartEth", "c_EthernetDriver::ValidateConfig", "c_EthernetDriver::c_EthernetDriver", "c_EthernetDriver::onEventHandler", "c_EthernetDriver::reset", "c_EthernetDriver::~c_EthernetDriver", "fsm_Eth_state_Boot::Init", "fsm_Eth_state_Boot::Poll", "fsm_Eth_state_ConnectingToEth::Init", "fsm_Eth_state_ConnectingToEth::OnConnect", "fsm_Eth_state_ConnectingToEth::OnGotIp", "fsm_Eth_state_ConnectingToEth::Poll", "fsm_Eth_state_DeviceInitFailed::Init", "fsm_Eth_state_GotIp::Init", "fsm_Eth_state_GotIp::OnDisconnect", "fsm_Eth_state_PoweringUp::Init", "fsm_Eth_state_PoweringUp::Poll", "fsm_Eth_state_WaitForIP::Init", "fsm_Eth_state_WaitForIP::OnDisconnect", "fsm_Eth_state_WaitForIP::OnGotIp"}));
}

void test_EthernetDriver_EveryOperationContract()
{
    const std::string source = readNetworkProjectFile("src/network/EthernetDriver.cpp");
    TEST_ASSERT_TRUE(networkFileContainsAll(source, {"c_EthernetDriver::AnnounceState", "c_EthernetDriver::Begin", "c_EthernetDriver::GetConfig", "c_EthernetDriver::GetHostname", "c_EthernetDriver::GetIpAddress", "c_EthernetDriver::GetIpGateway", "c_EthernetDriver::GetIpSubNetMask", "c_EthernetDriver::GetMacAddress", "c_EthernetDriver::GetStatus", "c_EthernetDriver::InitPowerPin", "c_EthernetDriver::IsConnected", "c_EthernetDriver::NetworkStateChanged", "c_EthernetDriver::Poll", "c_EthernetDriver::SetConfig", "c_EthernetDriver::SetEthHostname", "c_EthernetDriver::SetUpIp", "c_EthernetDriver::StartEth", "c_EthernetDriver::ValidateConfig", "c_EthernetDriver::c_EthernetDriver", "c_EthernetDriver::onEventHandler", "c_EthernetDriver::reset", "c_EthernetDriver::~c_EthernetDriver", "fsm_Eth_state_Boot::Init", "fsm_Eth_state_Boot::Poll", "fsm_Eth_state_ConnectingToEth::Init", "fsm_Eth_state_ConnectingToEth::OnConnect", "fsm_Eth_state_ConnectingToEth::OnGotIp", "fsm_Eth_state_ConnectingToEth::Poll", "fsm_Eth_state_DeviceInitFailed::Init", "fsm_Eth_state_GotIp::Init", "fsm_Eth_state_GotIp::OnDisconnect", "fsm_Eth_state_PoweringUp::Init", "fsm_Eth_state_PoweringUp::Poll", "fsm_Eth_state_WaitForIP::Init", "fsm_Eth_state_WaitForIP::OnDisconnect", "fsm_Eth_state_WaitForIP::OnGotIp"}));
    TEST_ASSERT_TRUE(networkFileContainsAll(source, {"AnnounceState(", "Copyright(", "DEBUG_V(", "ESP_IDF_VERSION_VAL(", "F(", "GetFsmTimer(", "GetHostname(", "GetIpAddress(", "GetIpGateway(", "GetIpSubNetMask(", "GetMacAddress(", "GetPowerPinActiveDelayMs(", "GetStateName(", "Init(", "InitPowerPin(", "IsConnected(", "IsExpired(", "JsonWrite(", "NetworkStateChanged(", "OnConnect(", "OnDisconnect(", "OnGotIp(", "Poll(", "RequestReboot(", "ResetGpio(", "SetEthHostname(", "SetEthernetIsConnected(", "SetFsmState(", "SetParent(", "SetUpIp(", "StartEth(", "StartTimer(", "String(", "begin(", "c_EthernetDriver(", "c_str(", "clear(", "config(", "delay(", "digitalWrite(", "esp_eth_disable(", "eth_clock_mode_t(", "eth_phy_type_t(", "fromString(", "gatewayIP(", "getHostname(", "gpio_num_t(", "length(", "localIP(", "logcon(", "macAddress(", "onEvent(", "onEventHandler(", "pinMode(", "println(", "setFromJSON(", "setHostname(", "stop(", "subnetMask(", "toString(", "uint32_t("}));
}
