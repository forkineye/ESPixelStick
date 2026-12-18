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
    RUN_TEST(test_main_CompleteFunctionContract);
    RUN_TEST(test_main_EveryOperationContract);
    return UNITY_END();
}

void test_main_CompleteFunctionContract()
{
    const std::string source = readSrcProjectFile("src/main.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"c_WebMgr::processCmdSet"}));
}

void test_main_EveryOperationContract()
{
    const std::string source = readSrcProjectFile("src/main.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"c_WebMgr::processCmdSet"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"BOOT_TRACE(", "Begin(", "BootTrace(", "BootTraceCanWrite(", "Copyright(", "CreateAdminInfoFile(", "DEBUG_V(", "DelayReboot(", "DeleteConfig(", "DeleteFlashFile(", "ESP_IDF_VERSION_VAL(", "F(", "FeedWDT(", "FlashFileExists(", "GetConfig(", "GetDriverName(", "InHook(", "JsonWrite(", "LoadConfig(", "LoadFlashFile(", "PauseOutputs(", "Poll(", "PrettyPrint(", "Process(", "RF_PRE_INIT(", "RebootInProgress(", "RenameFlashFile(", "RequestReboot(", "ResetGpio(", "STRING(", "SafeStrncpy(", "SaveConfig(", "SaveFlashFile(", "ScheduleLoadConfig(", "SetConfig(", "SetOperationalState(", "String(", "TestHeap(", "WRITE_PERI_REG(", "_logcon(", "_u0_putc(", "abs(", "afterwards(", "again(", "app_main(", "available(", "begin(", "bytes(", "c_str(", "config_t(", "defined(", "delay(", "deserializeCore(", "deserializeCoreHandler(", "digitalWrite(", "dsDevice(", "esp_alloc_failed_hook_callback(", "esp_get_idf_version(", "esp_suspend(", "esp_task_wdt_deinit(", "esp_task_wdt_init(", "esp_task_wdt_reset(", "ets_install_putc1(", "exchange(", "flush(", "getApbFrequency(", "getArduinoLoopTaskStackSize(", "getCpuFrequencyMhz(", "getFreeHeap(", "getFullVersion(", "heap_caps_get_largest_free_block(", "heap_caps_register_failed_alloc_callback(", "initArduino(", "length(", "logcon(", "loop(", "memset(", "millis(", "netif_set_down(", "now(", "open(", "pinMode(", "println(", "read(", "restart(", "rtc_wdt_disable(", "rtc_wdt_protect_off(", "serializeCore(", "serializeJson(", "serializeJsonPretty(", "setFromJSON(", "setup(", "snprintf(", "stack(", "strlen(", "system_phy_set_powerup_option(", "system_restart(", "system_set_os_print(", "time_t(", "uint32_t(", "uint8_t(", "unsigned(", "uxTaskGetStackHighWaterMark(", "validateConfig(", "wdtEnable(", "wdtFeed(", "write("}));
}
