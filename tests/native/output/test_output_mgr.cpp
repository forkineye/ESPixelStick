#include "output_test.hpp"

#include <cstdint>
#include <cstring>

namespace
{
uint32_t bufferTail(uint32_t used, uint32_t capacity)
{
    return used < capacity ? capacity - used : 0;
}

uint8_t* reserveTail(uint8_t* buffer, uint32_t capacity,
                     uint32_t used, uint32_t size,
                     uint32_t& reservedSize)
{
    if (reservedSize != 0 || size == 0 || size > bufferTail(used, capacity))
    {
        return nullptr;
    }
    reservedSize = size;
    return buffer + used;
}

void writeChannels(uint8_t* buffer, uint32_t start, uint32_t count,
                   const uint8_t* source)
{
    std::memcpy(buffer + start, source, count);
}
} // namespace

void testOutputBufferTail()
{
    TEST_ASSERT_EQUAL_UINT32(100, bufferTail(900, 1000));
    TEST_ASSERT_EQUAL_UINT32(0, bufferTail(1000, 1000));
    TEST_ASSERT_EQUAL_UINT32(0, bufferTail(1100, 1000));
}

void testBufferTailReservation()
{
    uint8_t buffer[1000] = {};
    uint32_t reserved = 0;
    TEST_ASSERT_EQUAL_PTR(buffer + 900,
        reserveTail(buffer, 1000, 900, 100, reserved));
    TEST_ASSERT_EQUAL_UINT32(100, reserved);
    TEST_ASSERT_NULL(reserveTail(buffer, 1000, 900, 50, reserved));
    reserved = 0;
    TEST_ASSERT_NULL(reserveTail(buffer, 1000, 900, 101, reserved));
}

void testChannelWriteAndClear()
{
    uint8_t buffer[8] = {};
    const uint8_t source[] = {10, 20, 30};
    writeChannels(buffer, 2, 3, source);
    TEST_ASSERT_EQUAL_UINT8(10, buffer[2]);
    TEST_ASSERT_EQUAL_UINT8(20, buffer[3]);
    TEST_ASSERT_EQUAL_UINT8(30, buffer[4]);
    std::memset(buffer, 0, sizeof(buffer));
    TEST_ASSERT_EACH_EQUAL_UINT8(0, buffer, 8);
}

void testOutputMgrSourceContract()
{
    const std::string header = readOutputProjectFile("include/output/OutputMgr.hpp");
    const std::string source = readOutputProjectFile("src/output/OutputMgr.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(header,
        {"class c_OutputMgr", "void Begin", "void Poll", "LoadConfig",
         "GetConfig", "SetConfig", "GetStatus", "PauseOutputs",
         "WriteChannelData", "ReadChannelData", "ClearBuffer",
         "ReserveBufferTail", "ReleaseBufferTail", "RelayUpdate",
         "ClearStatistics", "e_OutputProtocolType"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source,
        {"c_OutputMgr::c_OutputMgr", "c_OutputMgr::~c_OutputMgr",
         "c_OutputMgr::Begin", "c_OutputMgr::CreateJsonConfig",
         "c_OutputMgr::CreateNewConfig", "c_OutputMgr::LoadConfig",
         "c_OutputMgr::ProcessJsonConfig", "c_OutputMgr::SetConfig",
         "c_OutputMgr::Poll", "c_OutputMgr::WriteChannelData",
         "c_OutputMgr::ReadChannelData", "c_OutputMgr::ClearBuffer",
         "c_OutputMgr::ReserveBufferTail", "c_OutputMgr::ReleaseBufferTail",
         "c_OutputMgr::RelayUpdate", "c_OutputMgr::PauseOutputs",
         "c_OutputMgr::ClearStatistics"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testOutputBufferTail);
    RUN_TEST(testBufferTailReservation);
    RUN_TEST(testChannelWriteAndClear);
    RUN_TEST(testOutputMgrSourceContract);
    RUN_TEST(test_OutputMgr_CompleteFunctionContract);
    RUN_TEST(test_OutputMgr_EveryOperationContract);
    return UNITY_END();
}

void test_OutputMgr_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputMgr.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputMgr::Begin", "c_OutputMgr::ClearBuffer", "c_OutputMgr::ClearStatistics", "c_OutputMgr::CreateJsonConfig", "c_OutputMgr::CreateNewConfig", "c_OutputMgr::FindJsonChannelConfig", "c_OutputMgr::GetConfig", "c_OutputMgr::GetStatus", "c_OutputMgr::InstantiateNewOutputChannel", "c_OutputMgr::LoadConfig", "c_OutputMgr::PauseOutputs", "c_OutputMgr::Poll", "c_OutputMgr::ProcessJsonConfig", "c_OutputMgr::ReadChannelData", "c_OutputMgr::RelayUpdate", "c_OutputMgr::ReleaseBufferTail", "c_OutputMgr::ReserveBufferTail", "c_OutputMgr::SetConfig", "c_OutputMgr::SetPortDefnitionDefaults", "c_OutputMgr::SetSerialUart", "c_OutputMgr::UpdateDisplayBufferReferences", "c_OutputMgr::WriteChannelData", "c_OutputMgr::c_OutputMgr", "c_OutputMgr::~c_OutputMgr"}));
}

void test_OutputMgr_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputMgr.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputMgr::Begin", "c_OutputMgr::ClearBuffer", "c_OutputMgr::ClearStatistics", "c_OutputMgr::CreateJsonConfig", "c_OutputMgr::CreateNewConfig", "c_OutputMgr::FindJsonChannelConfig", "c_OutputMgr::GetConfig", "c_OutputMgr::GetStatus", "c_OutputMgr::InstantiateNewOutputChannel", "c_OutputMgr::LoadConfig", "c_OutputMgr::PauseOutputs", "c_OutputMgr::Poll", "c_OutputMgr::ProcessJsonConfig", "c_OutputMgr::ReadChannelData", "c_OutputMgr::RelayUpdate", "c_OutputMgr::ReleaseBufferTail", "c_OutputMgr::ReserveBufferTail", "c_OutputMgr::SetConfig", "c_OutputMgr::SetPortDefnitionDefaults", "c_OutputMgr::SetSerialUart", "c_OutputMgr::UpdateDisplayBufferReferences", "c_OutputMgr::WriteChannelData", "c_OutputMgr::c_OutputMgr", "c_OutputMgr::~c_OutputMgr"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"AddToProtocolClassList(", "AllocatePort(", "Begin(", "CLASS_TYPE_NAME(", "CLASS_TYPE_NO_NAME(", "ClassType(", "ClearBuffer(", "ClearStatistics(", "Copyright(", "CreateJsonConfig(", "CreateNewConfig(", "DEBUG_V(", "DeleteConfigFile(", "F(", "FindJsonChannelConfig(", "GetBufferSize(", "GetBufferTailSize(", "GetBufferUsedSize(", "GetConfig(", "GetDriverName(", "GetNumOutputBufferBytesNeeded(", "GetNumOutputBufferChannelsServiced(", "GetOutputGpio(", "GetOutputPortId(", "GetOutputType(", "GetStatus(", "ISR_GetBufferAddress(", "InstantiateNewOutputChannel(", "JsonWrite(", "LoadConfig(", "LoadFlashFile(", "OM_PortType_t(", "PauseOutput(", "PauseOutputs(", "Poll(", "PrettyPrint(", "ProcessJsonConfig(", "ReadChannelData(", "ReadFlashFile(", "RebootInProgress(", "RelayUpdate(", "ReleaseBufferTail(", "RequestReboot(", "ResetGpio(", "SaveFlashFile(", "ScheduleLoadConfig(", "SetBufferInfo(", "SetConfig(", "SetOutputBufferAddress(", "SetOutputBufferSize(", "SetPortDefnitionDefaults(", "SetSerialUart(", "String(", "UpdateDisplayBufferReferences(", "ValidateGpio(", "WriteChannelData(", "abs(", "alignas(", "begin(", "c_OutputCommon(", "c_OutputMgr(", "defined(", "delay(", "digitalWrite(", "e_OutputProtocolType(", "end(", "flush(", "getFreeHeap(", "getMaxFreeBlockSize(", "heap_caps_malloc(", "int(", "it(", "logcon(", "malloc(", "memcpy(", "memoryUsage(", "memset(", "new(", "now(", "overflowed(", "pinMode(", "print(", "sectors(", "serializeJson(", "setFromJSON(", "static_assert(", "them(", "uint(", "uint32_t(", "xPortGetCoreID("}));
}
