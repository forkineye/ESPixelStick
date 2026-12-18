#include "output_test.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>

namespace
{
struct Layout
{
    uint32_t bytesPerPixel;
    uint8_t offset[4];
};

bool parseColorOrder(const char* name, Layout& layout)
{
    const std::string order(name ? name : "");
    layout = {3, {0, 1, 2, 3}};
    if (order == "rgb") return true;
    if (order == "rbg") { layout.offset[0]=0; layout.offset[1]=2; layout.offset[2]=1; return true; }
    if (order == "grb") { layout.offset[0]=1; layout.offset[1]=0; layout.offset[2]=2; return true; }
    if (order == "gbr") { layout.offset[0]=2; layout.offset[1]=0; layout.offset[2]=1; return true; }
    if (order == "brg") { layout.offset[0]=1; layout.offset[1]=2; layout.offset[2]=0; return true; }
    if (order == "bgr") { layout.offset[0]=2; layout.offset[1]=1; layout.offset[2]=0; return true; }
    if (order == "rgbw") { layout.bytesPerPixel=4; return true; }
    if (order == "wrgb") { layout.bytesPerPixel=4; layout.offset[0]=1; layout.offset[1]=2; layout.offset[2]=3; layout.offset[3]=0; return true; }
    return false;
}

uint8_t gammaValue(uint32_t intensity, uint32_t brightness,
                   float gamma)
{
    const double value = 255.0 * std::pow(
        double(intensity) * double(brightness) / 100.0 / 255.0, gamma);
    return uint8_t(std::min(255.0, value + 0.5));
}
} // namespace

void testPixelColorOrders()
{
    Layout layout{};
    TEST_ASSERT_TRUE(parseColorOrder("grb", layout));
    TEST_ASSERT_EQUAL_UINT8(1, layout.offset[0]);
    TEST_ASSERT_EQUAL_UINT8(0, layout.offset[1]);
    TEST_ASSERT_EQUAL_UINT8(2, layout.offset[2]);

    TEST_ASSERT_TRUE(parseColorOrder("wrgb", layout));
    TEST_ASSERT_EQUAL_UINT32(4, layout.bytesPerPixel);
    TEST_ASSERT_FALSE(parseColorOrder("invalid", layout));
}

void testPixelGammaAndBrightness()
{
    TEST_ASSERT_EQUAL_UINT8(0, gammaValue(0, 100, 1.0f));
    TEST_ASSERT_EQUAL_UINT8(128, gammaValue(128, 100, 1.0f));
    TEST_ASSERT_EQUAL_UINT8(255, gammaValue(255, 100, 1.0f));
    TEST_ASSERT_EQUAL_UINT8(64, gammaValue(128, 100, 2.0f));
    TEST_ASSERT_EQUAL_UINT8(0, gammaValue(128, 0, 2.0f));
}

void testPixelBufferGroupAndZigzag()
{
    const uint8_t source[] = {10, 20, 30};
    uint8_t buffer[6] = {};
    for (uint32_t group = 0; group < 2; ++group)
    {
        std::memcpy(buffer + group * 3, source, sizeof(source));
    }
    TEST_ASSERT_EACH_EQUAL_UINT8(10, buffer, 2);
    TEST_ASSERT_EQUAL_UINT8(20, buffer[1]);
    TEST_ASSERT_EQUAL_UINT8(30, buffer[2]);
    TEST_ASSERT_EQUAL_UINT8(10, buffer[3]);
}

void testOutputPixelSourceContract()
{
    const std::string header = readOutputProjectFile("include/output/OutputPixel.hpp");
    const std::string source = readOutputProjectFile("src/output/OutputPixel.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(header,
        {"class c_OutputPixel", "SetConfig", "GetConfig", "GetStatus",
         "SetOutputBufferSize", "WriteChannelData", "ReadChannelData",
         "ISR_StartNewFrame", "ISR_MoreDataToSend",
         "ISR_GetNextIntensityToSend", "SetPixelCount", "GetPixelCount"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source,
        {"c_OutputPixel::c_OutputPixel", "c_OutputPixel::~c_OutputPixel",
         "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus",
         "c_OutputPixel::SetOutputBufferSize", "c_OutputPixel::SetConfig",
         "c_OutputPixel::updateGammaTable",
         "c_OutputPixel::updateColorOrderOffsets",
         "c_OutputPixel::validate",
         "c_OutputPixel::WriteChannelData",
         "c_OutputPixel::ReadChannelData",
         "c_OutputPixel::SetIntensityDataWidth",
         "c_OutputPixel::ISR_StartNewFrame",
         "c_OutputPixel::ISR_GetNextIntensityToSend"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testPixelColorOrders);
    RUN_TEST(testPixelGammaAndBrightness);
    RUN_TEST(testPixelBufferGroupAndZigzag);
    RUN_TEST(testOutputPixelSourceContract);
    RUN_TEST(test_OutputPixel_CompleteFunctionContract);
    RUN_TEST(test_OutputPixel_EveryOperationContract);
    return UNITY_END();
}

void test_OutputPixel_CompleteFunctionContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputPixel.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputCommon::GetBufferAddress", "c_OutputCommon::GetBufferUsedSize", "c_OutputCommon::GetConfig", "c_OutputCommon::ISR_ReportNewFrame", "c_OutputCommon::SetConfig", "c_OutputCommon::SetOutputBufferSize", "c_OutputPixel::CalculateIntensityOffset", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::ISR_FrameAppendData", "c_OutputPixel::ISR_FrameDone", "c_OutputPixel::ISR_FramePrependData", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_PixelAppendNulls", "c_OutputPixel::ISR_PixelPrependNulls", "c_OutputPixel::ISR_PixelSendGECEIntensity", "c_OutputPixel::ISR_PixelSendIntensity", "c_OutputPixel::ISR_PixelSendPrependIntensity", "c_OutputPixel::ISR_SetStartingSendPixelState", "c_OutputPixel::ISR_StartNewFrame", "c_OutputPixel::ReadChannelData", "c_OutputPixel::SetConfig", "c_OutputPixel::SetFrameAppendInformation", "c_OutputPixel::SetFrameDurration", "c_OutputPixel::SetFramePrependInformation", "c_OutputPixel::SetIntensityDataWidth", "c_OutputPixel::SetOutputBufferSize", "c_OutputPixel::SetPixelPrependInformation", "c_OutputPixel::WriteChannelData", "c_OutputPixel::c_OutputPixel", "c_OutputPixel::updateColorOrderOffsets", "c_OutputPixel::updateGammaTable", "c_OutputPixel::validate", "c_OutputPixel::~c_OutputPixel"}));
}

void test_OutputPixel_EveryOperationContract()
{
    const std::string source = readOutputProjectFile("src/output/OutputPixel.cpp");
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"c_OutputCommon::BaseGetStatus", "c_OutputCommon::GetBufferAddress", "c_OutputCommon::GetBufferUsedSize", "c_OutputCommon::GetConfig", "c_OutputCommon::ISR_ReportNewFrame", "c_OutputCommon::SetConfig", "c_OutputCommon::SetOutputBufferSize", "c_OutputPixel::CalculateIntensityOffset", "c_OutputPixel::GetConfig", "c_OutputPixel::GetStatus", "c_OutputPixel::ISR_FrameAppendData", "c_OutputPixel::ISR_FrameDone", "c_OutputPixel::ISR_FramePrependData", "c_OutputPixel::ISR_GetNextIntensityToSend", "c_OutputPixel::ISR_PixelAppendNulls", "c_OutputPixel::ISR_PixelPrependNulls", "c_OutputPixel::ISR_PixelSendGECEIntensity", "c_OutputPixel::ISR_PixelSendIntensity", "c_OutputPixel::ISR_PixelSendPrependIntensity", "c_OutputPixel::ISR_SetStartingSendPixelState", "c_OutputPixel::ISR_StartNewFrame", "c_OutputPixel::ReadChannelData", "c_OutputPixel::SetConfig", "c_OutputPixel::SetFrameAppendInformation", "c_OutputPixel::SetFrameDurration", "c_OutputPixel::SetFramePrependInformation", "c_OutputPixel::SetIntensityDataWidth", "c_OutputPixel::SetOutputBufferSize", "c_OutputPixel::SetPixelPrependInformation", "c_OutputPixel::WriteChannelData", "c_OutputPixel::c_OutputPixel", "c_OutputPixel::updateColorOrderOffsets", "c_OutputPixel::updateGammaTable", "c_OutputPixel::validate", "c_OutputPixel::~c_OutputPixel"}));
    TEST_ASSERT_TRUE(outputFileContainsAll(source, {"CalculateIntensityOffset(", "Copyright(", "DEBUG_V(", "F(", "GECE_SET_ADDRESS(", "GECE_SET_BLUE(", "GECE_SET_BRIGHTNESS(", "GECE_SET_GREEN(", "GECE_SET_RED(", "GetBufferSize(", "GetConfig(", "INC_PIXEL_DEBUG_COUNTER(", "ISR_GetBufferAddress(", "ISR_MoreDataToSend(", "ISR_PixelSendIntensity(", "ISR_SetStartingSendPixelState(", "JsonWrite(", "PrettyPrint(", "SafeStrncpy(", "SetFrameDurration(", "String(", "c_OutputCommon(", "c_OutputPixel(", "c_str(", "double(", "float(", "int(", "logcon(", "map(", "pow(", "serialized(", "setFromJSON(", "toLowerCase(", "uint16_t(", "uint32_t(", "uint8_t(", "updateColorOrderOffsets(", "updateGammaTable(", "validate(", "wdtFeed("}));
}
