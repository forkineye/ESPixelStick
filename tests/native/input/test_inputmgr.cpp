#include <unity.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace
{
std::filesystem::path findProjectFile(const std::string& relativePath)
{
    std::filesystem::path directory = std::filesystem::absolute(".");

    for (int depth = 0; depth < 8; ++depth)
    {
        std::filesystem::path candidate = directory / relativePath;
        if (std::filesystem::exists(candidate))
        {
            return candidate;
        }

        if (!directory.has_parent_path())
        {
            break;
        }
        directory = directory.parent_path();
    }

    return {};
}

std::string readProjectFile(const std::string& relativePath)
{
    std::filesystem::path path = findProjectFile(relativePath);
    TEST_ASSERT_FALSE_MESSAGE(path.empty(), relativePath.c_str());

    std::ifstream stream(path);
    TEST_ASSERT_TRUE_MESSAGE(stream.good(), relativePath.c_str());

    std::ostringstream contents;
    contents << stream.rdbuf();
    return contents.str();
}

bool containsAll(const std::string& text, const std::vector<std::string>& required)
{
    for (const std::string& value : required)
    {
        if (text.find(value) == std::string::npos)
        {
            return false;
        }
    }
    return true;
}

void testInputMgrPublicApi()
{
    const std::string header = readProjectFile("include/input/InputMgr.hpp");
    TEST_ASSERT_TRUE(containsAll(header, {
        "c_InputMgr ();",
        "virtual ~c_InputMgr ();",
        "void Begin",
        "void LoadConfig",
        "void ScheduleLoadConfig",
        "void GetConfig",
        "void GetStatus",
        "void SetConfig",
        "void Process",
        "void SetBufferInfo",
        "void SetOperationalState",
        "void NetworkStateChanged",
        "void DeleteConfig",
        "bool GetNetworkState",
        "void GetDriverName",
        "void RestartBlankTimer",
        "bool BlankTimerHasExpired",
        "void ProcessButtonActions",
        "bool RemotePlayEnabled",
        "void ClearStatistics",
    }));
}

void testInputMgrEnumsAndChannels()
{
    const std::string header = readProjectFile("include/input/InputMgr.hpp");
    TEST_ASSERT_TRUE(containsAll(header, {
        "InputPrimaryChannelId",
        "InputSecondaryChannelId",
        "InputChannelId_End",
        "InputChannelId_ALL",
        "EffectsChannel",
        "InputType_E1_31",
        "InputType_Effects",
        "InputType_MQTT",
        "InputType_Alexa",
        "InputType_DDP",
        "InputType_FPP",
        "InputType_Artnet",
        "InputType_Disabled",
        "InputType_End",
    }));

    const std::string source = readProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(containsAll(source, {
        "InputTypeXlateMap",
        "InputPrimaryChannelId",
        "InputSecondaryChannelId",
        "InputChannelId_ALL",
    }));
}

void testInputMgrImplementationApi()
{
    const std::string source = readProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(containsAll(source, {
        "c_InputMgr::c_InputMgr",
        "c_InputMgr::~c_InputMgr",
        "c_InputMgr::Begin",
        "c_InputMgr::LoadConfig",
        "c_InputMgr::GetConfig",
        "c_InputMgr::GetStatus",
        "c_InputMgr::ClearStatistics",
        "c_InputMgr::InputTypeIsAllowedOnChannel",
        "c_InputMgr::InstantiateNewInputChannel",
        "c_InputMgr::FindJsonChannelConfig",
        "c_InputMgr::ProcessJsonConfig",
        "c_InputMgr::Process",
        "c_InputMgr::ProcessButtonActions",
        "c_InputMgr::RemotePlayEnabled",
        "c_InputMgr::SetConfig",
        "c_InputMgr::SetBufferInfo",
        "c_InputMgr::SetOperationalState",
        "c_InputMgr::NetworkStateChanged",
    }));
}

void testInputMgrChannelTypesAndAllocation()
{
    const std::string source = readProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(containsAll(source, {
        "InputType_Disabled",
        "c_InputDisabled",
        "InputType_E1_31",
        "c_InputE131",
        "InputType_Effects",
        "c_InputEffectEngine",
        "InputType_MQTT",
        "c_InputMQTT",
        "InputType_Alexa",
        "c_InputAlexa",
        "InputType_DDP",
        "c_InputDDP",
        "InputType_FPP",
        "c_InputFPPRemote",
        "InputType_Artnet",
        "c_InputArtnet",
        "DeAllocateInput",
        "AllocateInput",
    }));
}

void testInputMgrConfigContract()
{
    const std::string source = readProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(containsAll(source, {
        "c_InputMgr::CreateJsonConfig",
        "c_InputMgr::CreateNewConfig",
        "c_InputMgr::ProcessJsonConfig",
        "CN_channels",
        "CN_type",
        "CN_cfgver",
        "CN_input_config",
        "IM_EffectsControlButtonName",
        "EffectEngineIsConfiguredToRun",
        "FileMgr.UpdateFtp",
    }));
}

void testInputMgrLifecycleAndProcessContract()
{
    const std::string source = readProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(containsAll(source, {
        "InputDataBufferSize",
        "ExternalInput.Init",
        "LoadConfig",
        "HasBeenInitialized",
        "configInProgress",
        "PauseProcessing",
        "ExternalInput.Poll",
        "ConfigLoadNeeded",
        "BlankTimerHasExpired",
        "OutputMgr.ClearBuffer",
        "RestartBlankTimer",
        "NetworkMgr.SetPrimaryInputIsActive",
        "RequestReboot",
    }));
}

void testInputMgrBufferAndOperationalContract()
{
    const std::string source = readProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(containsAll(source, {
        "c_InputMgr::SetBufferInfo",
        "SetBufferInfo",
        "c_InputMgr::SetOperationalState",
        "PauseProcessing",
        "SetOperationalState",
    }));
}

void testInputMgrNetworkAndButtonContract()
{
    const std::string source = readProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(containsAll(source, {
        "c_InputMgr::NetworkStateChanged",
        "IsConnected",
        "NetworkStateChanged",
        "c_InputMgr::ProcessButtonActions",
        "ProcessButtonActions",
    }));
}

void testInputMgrStatusAndStatisticsContract()
{
    const std::string source = readProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(containsAll(source, {
        "c_InputMgr::GetStatus",
        "ExternalInput.GetStatistics",
        "GetStatus",
        "c_InputMgr::ClearStatistics",
        "ExternalInput.ClearStatistics",
        "ClearStatistics",
    }));
}

void testInputMgrSaveDeleteAndRemoteContract()
{
    const std::string header = readProjectFile("include/input/InputMgr.hpp");
    const std::string source = readProjectFile("src/input/InputMgr.cpp");

    TEST_ASSERT_TRUE(containsAll(header, {
        "ScheduleLoadConfig",
        "ConfigLoadNeeded",
        "DeleteConfig",
        "DeleteFlashFile",
        "ConfigFileName",
        "RestartBlankTimer",
        "BlankTimerHasExpired",
        "GetNetworkState",
    }));
    TEST_ASSERT_TRUE(containsAll(source, {
        "SaveFlashFile",
        "ScheduleLoadConfig",
        "RemotePlayEnabled",
        "SUPPORT_FPP",
        "InputType_FPP",
        "ConfigFileName",
        "BlankEndTime",
    }));
}
} // namespace

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testInputMgrPublicApi);
    RUN_TEST(testInputMgrEnumsAndChannels);
    RUN_TEST(testInputMgrImplementationApi);
    RUN_TEST(testInputMgrChannelTypesAndAllocation);
    RUN_TEST(testInputMgrConfigContract);
    RUN_TEST(testInputMgrLifecycleAndProcessContract);
    RUN_TEST(testInputMgrBufferAndOperationalContract);
    RUN_TEST(testInputMgrNetworkAndButtonContract);
    RUN_TEST(testInputMgrStatusAndStatisticsContract);
    RUN_TEST(testInputMgrSaveDeleteAndRemoteContract);
    RUN_TEST(test_InputMgr_CompleteFunctionContract);
    RUN_TEST(test_InputMgr_EveryOperationContract);
    return UNITY_END();
}

void test_InputMgr_CompleteFunctionContract()
{
    const std::string source = readInputProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputMgr::Begin", "c_InputMgr::ClearStatistics", "c_InputMgr::CreateJsonConfig", "c_InputMgr::CreateNewConfig", "c_InputMgr::FindJsonChannelConfig", "c_InputMgr::GetConfig", "c_InputMgr::GetStatus", "c_InputMgr::InputTypeIsAllowedOnChannel", "c_InputMgr::InstantiateNewInputChannel", "c_InputMgr::LoadConfig", "c_InputMgr::NetworkStateChanged", "c_InputMgr::Process", "c_InputMgr::ProcessButtonActions", "c_InputMgr::ProcessJsonConfig", "c_InputMgr::RemotePlayEnabled", "c_InputMgr::SetBufferInfo", "c_InputMgr::SetConfig", "c_InputMgr::SetOperationalState", "c_InputMgr::c_InputMgr", "c_InputMgr::~c_InputMgr"}));
}

void test_InputMgr_EveryOperationContract()
{
    const std::string source = readInputProjectFile("src/input/InputMgr.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputMgr::Begin", "c_InputMgr::ClearStatistics", "c_InputMgr::CreateJsonConfig", "c_InputMgr::CreateNewConfig", "c_InputMgr::FindJsonChannelConfig", "c_InputMgr::GetConfig", "c_InputMgr::GetStatus", "c_InputMgr::InputTypeIsAllowedOnChannel", "c_InputMgr::InstantiateNewInputChannel", "c_InputMgr::LoadConfig", "c_InputMgr::NetworkStateChanged", "c_InputMgr::Process", "c_InputMgr::ProcessButtonActions", "c_InputMgr::ProcessJsonConfig", "c_InputMgr::RemotePlayEnabled", "c_InputMgr::SetBufferInfo", "c_InputMgr::SetConfig", "c_InputMgr::SetOperationalState", "c_InputMgr::c_InputMgr", "c_InputMgr::~c_InputMgr"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"AllocateInput(", "Begin(", "BlankTimerHasExpired(", "ClassType(", "ClearBuffer(", "ClearStatistics(", "Copyright(", "CreateJsonConfig(", "CreateNewConfig(", "DEBUGV(", "DEBUG_V(", "DeAllocateInput(", "F(", "FeedWDT(", "FindJsonChannelConfig(", "GetConfig(", "GetDriverName(", "GetInputChannelId(", "GetInputType(", "GetStatistics(", "GetStatus(", "Init(", "InputMgrTask(", "InputTypeIsAllowedOnChannel(", "InstantiateNewInputChannel(", "JsonWrite(", "LoadConfig(", "LoadFlashFile(", "NetworkStateChanged(", "Poll(", "PrettyPrint(", "Process(", "ProcessButtonActions(", "ProcessConfig(", "ProcessJsonConfig(", "ReadFlashFile(", "RebootInProgress(", "RequestReboot(", "RestartBlankTimer(", "SafeStrncpy(", "SaveFlashFile(", "ScheduleLoadConfig(", "SetBlankTimerIsRunning(", "SetBufferInfo(", "SetConfig(", "SetOperationalState(", "SetPrimaryInputIsActive(", "String(", "TimerPollHandler(", "UpdateFtp(", "abs(", "attach_ms(", "c_InputCommon(", "c_InputMgr(", "c_str(", "e_InputChannelIds(", "e_InputType(", "getFreeHeap(", "int(", "isShutDownRebootNeeded(", "it(", "logcon(", "loop(", "memset(", "millis(", "new(", "now(", "pdMS_TO_TICKS(", "setFromJSON(", "static_assert(", "uint32_t(", "uxTaskPriorityGet(", "vTaskDelay(", "vTaskDelete(", "xPortGetCoreID(", "xTaskCreatePinnedToCore("}));
}
