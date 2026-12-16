#include "output_test.hpp"
void testOutputRmtV5(){const auto h=readOutputProjectFile("include/output/OutputRmt.hpp"); const auto s=readOutputProjectFile("src/output/OutputRmtV5.cpp"); TEST_ASSERT_TRUE(outputFileContainsAll(h,{"class c_OutputRmt","Begin","SetConfig","GetConfig","WriteData"})); TEST_ASSERT_TRUE(outputFileContainsAll(s,{"c_OutputRmt::c_OutputRmt","c_OutputRmt::~c_OutputRmt","c_OutputRmt::Begin","c_OutputRmt::SetConfig","c_OutputRmt::GetConfig"}));}
int main(){UNITY_BEGIN();RUN_TEST(testOutputRmtV5);return UNITY_END();}

void test_OutputRmtV5_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputRmtV5.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputRmt::Begin", "c_OutputRmt::GetStatus", "c_OutputRmt::ISR_CreateIntensityData", "c_OutputRmt::ISR_Handler", "c_OutputRmt::ISR_ResetRmtBlockPointers", "c_OutputRmt::ISR_TransferIntensityDataToRMT", "c_OutputRmt::PauseOutput", "c_OutputRmt::SetBitDuration", "c_OutputRmt::StartNewDataFrame", "c_OutputRmt::StartNewFrame", "c_OutputRmt::c_OutputRmt", "c_OutputRmt::~c_OutputRmt"}));
}

void test_OutputRmtV5_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputRmtV5.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputRmt::Begin", "c_OutputRmt::GetStatus", "c_OutputRmt::ISR_CreateIntensityData", "c_OutputRmt::ISR_Handler", "c_OutputRmt::ISR_ResetRmtBlockPointers", "c_OutputRmt::ISR_TransferIntensityDataToRMT", "c_OutputRmt::PauseOutput", "c_OutputRmt::SetBitDuration", "c_OutputRmt::StartNewDataFrame", "c_OutputRmt::StartNewFrame", "c_OutputRmt::c_OutputRmt", "c_OutputRmt::~c_OutputRmt"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"Copyright(", "DEBUG_V(", "ESP_ERROR_CHECK(", "ESP_ERROR_CHECK_WITHOUT_ABORT(", "ESP_IDF_VERSION_VAL(", "F(", "ISR_CreateIntensityData(", "ISR_GetNextIntensityBit(", "ISR_Handler(", "ISR_ResetRmtBlockPointers(", "ISR_TransferIntensityDataToRMT(", "ISR_encoder_callback(", "RMT_DEBUG_COUNTER(", "RMT_DEBUG_INC_COUNTER(", "RMT_Task(", "RequestReboot(", "StartNewDataFrame(", "StartNextFrame(", "String(", "WriteToBuffer(", "c_OutputRmt(", "ceil(", "defined(", "delay(", "digitalWrite(", "memset(", "pdMS_TO_TICKS(", "pinMode(", "print(", "rmt_disable(", "rmt_enable(", "rmt_new_simple_encoder(", "rmt_new_tx_channel(", "rmt_set_gpio(", "rmt_transmit(", "sys_delay_ms(", "uint(", "uint32_t(", "ulTaskNotifyTake(", "vTaskDelay(", "vTaskNotifyGiveFromISR(", "vTaskPrioritySet(", "xPortGetCoreID(", "xTaskCreatePinnedToCore(", "yield("}));
}
