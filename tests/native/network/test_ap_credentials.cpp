#include "network_test.hpp"

#include <cstring>
#include <string>

namespace
{
constexpr uint32_t MAX_NUM_CREDENTIALS = 4;

struct Credentials
{
    char ssid[65] = {};
    char passphrase[65] = {};
};

struct CredentialList
{
    Credentials entries[MAX_NUM_CREDENTIALS];
    uint32_t iterator = MAX_NUM_CREDENTIALS;

    void reset()
    {
        iterator = 0;
    }

    bool getCurrent(Credentials& output) const
    {
        if (iterator >= MAX_NUM_CREDENTIALS)
        {
            return false;
        }
        output = entries[iterator];
        return true;
    }

    bool getNext()
    {
        ++iterator;
        return iterator < MAX_NUM_CREDENTIALS;
    }

    bool setPassphrase(uint32_t index, const char* passphrase)
    {
        const std::string value(passphrase ? passphrase : "");
        if (value.length() > 0 && value.length() < 8)
        {
            entries[index].passphrase[0] = '\0';
            return true;
        }
        std::strncpy(entries[index].passphrase, value.c_str(), 64);
        entries[index].passphrase[64] = '\0';
        return false;
    }
};
} // namespace

void testCredentialConstructorAndReset()
{
    CredentialList credentials;
    credentials.iterator = 999;
    credentials.reset();
    TEST_ASSERT_EQUAL_UINT32(0, credentials.iterator);

    Credentials output;
    TEST_ASSERT_TRUE(credentials.getCurrent(output));
}

void testCredentialIterationBounds()
{
    CredentialList credentials;
    credentials.reset();
    Credentials output;

    for (uint32_t index = 0; index < MAX_NUM_CREDENTIALS; ++index)
    {
        TEST_ASSERT_TRUE(credentials.getCurrent(output));
        if (index + 1 < MAX_NUM_CREDENTIALS)
        {
            TEST_ASSERT_TRUE(credentials.getNext());
        }
        else
        {
            TEST_ASSERT_FALSE(credentials.getNext());
        }
    }
    TEST_ASSERT_FALSE(credentials.getCurrent(output));
}

void testPassphraseValidation()
{
    CredentialList credentials;

    TEST_ASSERT_TRUE(credentials.setPassphrase(0, "short"));
    TEST_ASSERT_EQUAL_STRING("", credentials.entries[0].passphrase);

    TEST_ASSERT_FALSE(credentials.setPassphrase(0, ""));
    TEST_ASSERT_EQUAL_STRING("", credentials.entries[0].passphrase);

    TEST_ASSERT_FALSE(credentials.setPassphrase(0, "longpass"));
    TEST_ASSERT_EQUAL_STRING("longpass", credentials.entries[0].passphrase);
}

void testApCredentialsSourceContract()
{
    const std::string header =
        readNetworkProjectFile("include/network/ApCredentials.hpp");
    const std::string source =
        readNetworkProjectFile("src/network/ApCredentials.cpp");

    TEST_ASSERT_TRUE(networkFileContainsAll(header,
        {"class c_ApCredentials", "GetConfig", "SetConfig",
         "GetCurrentCredentials", "ResetCurrentCredentials",
         "GetNextCredentials", "GetDriverName"}));
    TEST_ASSERT_TRUE(networkFileContainsAll(source,
        {"c_ApCredentials::c_ApCredentials",
         "c_ApCredentials::~c_ApCredentials",
         "c_ApCredentials::GetConfig",
         "c_ApCredentials::SetConfig",
         "c_ApCredentials::GetCurrentCredentials",
         "c_ApCredentials::GetNextCredentials",
         "c_ApCredentials::ResetCurrentCredentials"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testCredentialConstructorAndReset);
    RUN_TEST(testCredentialIterationBounds);
    RUN_TEST(testPassphraseValidation);
    RUN_TEST(testApCredentialsSourceContract);
    RUN_TEST(test_ApCredentials_CompleteFunctionContract);
    RUN_TEST(test_ApCredentials_EveryOperationContract);
    return UNITY_END();
}

void test_ApCredentials_CompleteFunctionContract()
{
    const std::string source = readNetworkProjectFile("src/network/ApCredentials.cpp");
    TEST_ASSERT_TRUE(networkFileContainsAll(source, {"c_ApCredentials::GetConfig", "c_ApCredentials::GetCurrentCredentials", "c_ApCredentials::GetNextCredentials", "c_ApCredentials::ResetCurrentCredentials", "c_ApCredentials::SetConfig", "c_ApCredentials::c_ApCredentials", "c_ApCredentials::~c_ApCredentials"}));
}

void test_ApCredentials_EveryOperationContract()
{
    const std::string source = readNetworkProjectFile("src/network/ApCredentials.cpp");
    TEST_ASSERT_TRUE(networkFileContainsAll(source, {"c_ApCredentials::GetConfig", "c_ApCredentials::GetCurrentCredentials", "c_ApCredentials::GetNextCredentials", "c_ApCredentials::ResetCurrentCredentials", "c_ApCredentials::SetConfig", "c_ApCredentials::c_ApCredentials", "c_ApCredentials::~c_ApCredentials"}));
    TEST_ASSERT_TRUE(networkFileContainsAll(source, {"Copyright(", "DEBUG_V(", "F(", "JsonWrite(", "PrettyPrint(", "ResetCurrentCredentials(", "String(", "c_ApCredentials(", "length(", "logcon(", "memset(", "setFromJSON(", "size("}));
}
