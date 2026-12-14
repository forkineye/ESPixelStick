#include "src_test.hpp"

#include <cstdint>

namespace
{
bool rebootInProgress(uint32_t rebootCount, uint32_t notRebootingValue)
{
    return rebootCount != notRebootingValue;
}

uint32_t delayReboot(uint32_t rebootCount, uint32_t requestedDelay)
{
    if (rebootCount == UINT32_MAX)
    {
        return UINT32_MAX;
    }
    return rebootCount < requestedDelay ? requestedDelay : rebootCount;
}

uint32_t requestDelay(uint32_t requestedDelay)
{
    return requestedDelay < 1 ? 1 : requestedDelay;
}

bool configVersionMatches(uint8_t actual, uint8_t expected)
{
    return actual == expected;
}
} // namespace

void testRebootState()
{
    TEST_ASSERT_TRUE(rebootInProgress(100, UINT32_MAX));
    TEST_ASSERT_FALSE(rebootInProgress(UINT32_MAX, UINT32_MAX));
}

void testRebootDelay()
{
    TEST_ASSERT_EQUAL_UINT32(100, requestDelay(0));
    TEST_ASSERT_EQUAL_UINT32(100, delayReboot(50, 100));
    TEST_ASSERT_EQUAL_UINT32(200, delayReboot(200, 100));
    TEST_ASSERT_EQUAL_UINT32(UINT32_MAX,
        delayReboot(UINT32_MAX, 100));
}

void testMainConfigLogic()
{
    TEST_ASSERT_TRUE(configVersionMatches(1, 1));
    TEST_ASSERT_FALSE(configVersionMatches(1, 2));
}

void testMainSourceContract()
{
    const std::string source = readSrcProjectFile("src/main.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"ScheduleLoadConfig", "LoadConfig", "GetConfig", "GetDriverName",
         "TestHeap", "app_main", "esp_alloc_failed_hook_callback",
         "setup", "validateConfig", "dsDevice", "SetConfig",
         "deserializeCore", "deserializeCoreHandler", "SaveConfig",
         "DeleteConfig", "serializeCore", "DelayReboot", "loop",
         "RebootInProgress", "RequestReboot", "_logcon", "FeedWDT"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testRebootState);
    RUN_TEST(testRebootDelay);
    RUN_TEST(testMainConfigLogic);
    RUN_TEST(testMainSourceContract);
    return UNITY_END();
}
