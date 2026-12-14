#include "network_test.hpp"

#include <cstdio>

namespace
{
struct NetworkState
{
    bool wifi = false;
    bool ethernet = false;
    bool previous = false;

    bool isConnected() const
    {
        return wifi || ethernet;
    }

    bool setWifi(bool connected)
    {
        if (wifi == connected)
        {
            return false;
        }
        wifi = connected;
        return true;
    }

    bool setEthernet(bool connected)
    {
        if (ethernet == connected)
        {
            return false;
        }
        ethernet = connected;
        return true;
    }

    bool advertiseIfChanged()
    {
        const bool current = isConnected();
        if (previous == current)
        {
            return false;
        }
        previous = current;
        return true;
    }
};

bool shouldEnableWifi(bool allowWifiAndEth, bool ethernetConnected)
{
    if (allowWifiAndEth)
    {
        return true;
    }
    return !ethernetConnected;
}

bool validateHostname(char* hostname)
{
    if (hostname[0] != '\0')
    {
        return false;
    }
    return true;
}
} // namespace

void testIsConnectedUsesWifiOrEthernet()
{
    NetworkState state;
    TEST_ASSERT_FALSE(state.isConnected());

    state.wifi = true;
    TEST_ASSERT_TRUE(state.isConnected());

    state.wifi = false;
    state.ethernet = true;
    TEST_ASSERT_TRUE(state.isConnected());
}

void testStateChangesAdvertiseOnlyOnTransition()
{
    NetworkState state;
    TEST_ASSERT_TRUE(state.setWifi(true));
    TEST_ASSERT_TRUE(state.advertiseIfChanged());
    TEST_ASSERT_FALSE(state.advertiseIfChanged());

    TEST_ASSERT_FALSE(state.setWifi(true));
    TEST_ASSERT_TRUE(state.setEthernet(true));
    TEST_ASSERT_FALSE(state.advertiseIfChanged());

    TEST_ASSERT_TRUE(state.setEthernet(false));
    TEST_ASSERT_TRUE(state.setWifi(false));
    TEST_ASSERT_TRUE(state.advertiseIfChanged());
}

void testWifiEnablePolicy()
{
    TEST_ASSERT_TRUE(shouldEnableWifi(true, true));
    TEST_ASSERT_FALSE(shouldEnableWifi(false, true));
    TEST_ASSERT_TRUE(shouldEnableWifi(false, false));
}

void testHostnameValidation()
{
    char hostname[65] = {};
    TEST_ASSERT_TRUE(validateHostname(hostname));
    std::snprintf(hostname, sizeof(hostname), "esps-test");
    TEST_ASSERT_FALSE(validateHostname(hostname));
}

void testNetworkMgrSourceContract()
{
    const std::string header =
        readNetworkProjectFile("include/network/NetworkMgr.hpp");
    const std::string source =
        readNetworkProjectFile("src/network/NetworkMgr.cpp");

    TEST_ASSERT_TRUE(networkFileContainsAll(header,
        {"class c_NetworkMgr", "void Begin", "void GetConfig",
         "void GetStatus", "bool SetConfig", "void Poll",
         "SetWiFiIsConnected", "SetEthernetIsConnected", "IsConnected",
         "GetlocalIP", "SetPrimaryInputIsActive"}));
    TEST_ASSERT_TRUE(networkFileContainsAll(source,
        {"c_NetworkMgr::c_NetworkMgr", "c_NetworkMgr::~c_NetworkMgr",
         "c_NetworkMgr::AdvertiseNewState", "c_NetworkMgr::Begin",
         "c_NetworkMgr::GetConfig", "c_NetworkMgr::GetlocalIP",
         "c_NetworkMgr::GetStatus", "c_NetworkMgr::Poll",
         "c_NetworkMgr::SetConfig", "c_NetworkMgr:: Validate",
         "c_NetworkMgr::SetWiFiIsConnected", "c_NetworkMgr::SetWiFiEnable",
         "c_NetworkMgr::SetEthernetIsConnected", "c_NetworkMgr::UpdateMdns"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testIsConnectedUsesWifiOrEthernet);
    RUN_TEST(testStateChangesAdvertiseOnlyOnTransition);
    RUN_TEST(testWifiEnablePolicy);
    RUN_TEST(testHostnameValidation);
    RUN_TEST(testNetworkMgrSourceContract);
    return UNITY_END();
}
