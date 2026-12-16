#include "output_test.hpp"
void testOutputRmtV4(){const auto h=readOutputProjectFile("include/output/OutputRmt.hpp"); const auto s=readOutputProjectFile("src/output/OutputRmtV4.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputRmt","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputRmt::c_OutputRmt","c_OutputRmt::~c_OutputRmt","c_OutputRmt::Begin","c_OutputRmt::SetConfig","c_OutputRmt::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputRmtV4);return UNITY_END();}

void test_OutputRmtV4_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputRmtV4.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputRmt::Begin", "c_OutputRmt::GetStatus", "c_OutputRmt::ISR_CreateIntensityData", "c_OutputRmt::ISR_Handler", "c_OutputRmt::ISR_ResetRmtBlockPointers", "c_OutputRmt::ISR_TransferIntensityDataToRMT", "c_OutputRmt::PauseOutput", "c_OutputRmt::SetBitDuration", "c_OutputRmt::StartNewDataFrame", "c_OutputRmt::StartNewFrame", "c_OutputRmt::c_OutputRmt", "c_OutputRmt::~c_OutputRmt"}));
}

void test_OutputRmtV4_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputRmtV4.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputRmt::Begin", "c_OutputRmt::GetStatus", "c_OutputRmt::ISR_CreateIntensityData", "c_OutputRmt::ISR_Handler", "c_OutputRmt::ISR_ResetRmtBlockPointers", "c_OutputRmt::ISR_TransferIntensityDataToRMT", "c_OutputRmt::PauseOutput", "c_OutputRmt::SetBitDuration", "c_OutputRmt::StartNewDataFrame", "c_OutputRmt::StartNewFrame", "c_OutputRmt::c_OutputRmt", "c_OutputRmt::~c_OutputRmt"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"ClearRmtInterrupts(", "Copyright(", "DEBUG_V(", "DisableRmtInterrupts(", "ESP_ERROR_CHECK(", "ESP_IDF_VERSION_VAL(", "EnableRmtInterrupts(", "F(", "ISR_CreateIntensityData(", "ISR_GetNextIntensityBit(", "ISR_Handler(", "ISR_ResetRmtBlockPointers(", "ISR_TransferIntensityDataToRMT(", "RMT_DEBUG_COUNTER(", "RMT_DEBUG_INC_COUNTER(", "RMT_DEFAULT_CONFIG_TX(", "RMT_Task(", "RequestReboot(", "ResetGpio(", "StartNewDataFrame(", "StartNextFrame(", "String(", "WriteToBuffer(", "c_OutputRmt(", "ceil(", "defined(", "delay(", "digitalWrite(", "esp_intr_alloc(", "memset(", "pdMS_TO_TICKS(", "pinMode(", "portYIELD_FROM_ISR(", "print(", "println(", "rmt_channel_t(", "rmt_config(", "rmt_intr_handler(", "rmt_isr_register(", "rmt_ll_enable_mem_access(", "rmt_ll_get_tx_end_interrupt_status(", "rmt_ll_get_tx_err_interrupt_status(", "rmt_ll_get_tx_thres_interrupt_status(", "rmt_ll_power_down_mem(", "rmt_ll_rx_set_mem_owner(", "rmt_ll_tx_reset_pointer(", "rmt_ll_tx_set_limit(", "rmt_ll_tx_start(", "rmt_ll_tx_stop(", "rmt_set_gpio(", "sys_delay_ms(", "uint(", "uint32_t(", "ulTaskNotifyTake(", "vPortYieldOtherCore(", "vTaskNotifyGiveFromISR(", "vTaskPrioritySet(", "xPortGetCoreID(", "xTaskCreatePinnedToCore(", "yield("}));
}
