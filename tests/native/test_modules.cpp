#include <unity.h>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

#include <ESPixelStick.h>
#include "output/OutputPixelData.hpp"
#include "service/fseq.h"
#include "utility/SaferStringConversion.hpp"

#undef assert
#define assert(condition) TEST_ASSERT_TRUE(condition)

namespace
{
void testSaferStringConversions()
{
    char color[8];
    assert(saferRgbToHtmlColorString(color, 0, 15, 255) == ESP_OK);
    assert(std::string(color) == "#000fff");

    assert(saferRgbToHtmlColorString(color, 255, 128, 1) == ESP_OK);
    assert(std::string(color) == "#ff8001");

    char formattedTime[12];
    assert(saferSecondsToFormattedMinutesAndSecondsString(formattedTime, 0) == ESP_OK);
    assert(std::string(formattedTime) == "0:00");
    assert(saferSecondsToFormattedMinutesAndSecondsString(formattedTime, 59) == ESP_OK);
    assert(std::string(formattedTime) == "0:59");
    assert(saferSecondsToFormattedMinutesAndSecondsString(formattedTime, 3600) == ESP_OK);
    assert(std::string(formattedTime) == "60:00");
    assert(saferSecondsToFormattedMinutesAndSecondsString(
               formattedTime, std::numeric_limits<uint32_t>::max()) == ESP_OK);
    assert(std::string(formattedTime) == "71582788:15");
}

void testFseqLittleEndianConversions()
{
    uint8_t data[8] = {};
    write16(data, 0xa1b2);
    assert(data[0] == 0xb2 && data[1] == 0xa1);
    assert(read16(data) == 0xa1b2);

    write32(data + 1, 0x89abcdef);
    assert(data[1] == 0xef && data[2] == 0xcd && data[3] == 0xab && data[4] == 0x89);
    assert(read32(data, 1) == 0x89abcdef);
    assert(read24(data + 1) == 0xabcdef);

    uint8_t wideValue[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
    assert(read64(wideValue, 0) == 0x8877665544332211ULL);
}

void testPixelColorOrderAndGamma()
{
    struct ExpectedColorOrder
    {
        const char* name;
        uint8_t bytesPerPixel;
        uint8_t offsets[4];
    };
    const ExpectedColorOrder supportedOrders[] = {
        {"RGB", 3, {0, 1, 2, 3}}, {"RBG", 3, {0, 2, 1, 3}},
        {"GBR", 3, {2, 0, 1, 3}}, {"GRB", 3, {1, 0, 2, 3}},
        {"BRG", 3, {1, 2, 0, 3}}, {"BGR", 3, {2, 1, 0, 3}},
        {"WRGB", 4, {1, 2, 3, 0}}, {"WRBG", 4, {1, 3, 2, 0}},
        {"WGBR", 4, {3, 1, 2, 0}}, {"WGRB", 4, {2, 1, 3, 0}},
        {"WBRG", 4, {2, 3, 1, 0}}, {"WBGR", 4, {3, 2, 1, 0}},
        {"RGBW", 4, {0, 1, 2, 3}}, {"RBGW", 4, {0, 2, 1, 3}},
        {"GBRW", 4, {2, 0, 1, 3}}, {"GRBW", 4, {1, 0, 2, 3}},
        {"BRGW", 4, {1, 2, 0, 3}}, {"BGRW", 4, {2, 1, 0, 3}},
    };

    OutputPixelData::ColorLayout layout = {};
    for (const ExpectedColorOrder& expected : supportedOrders)
    {
        assert(OutputPixelData::ParseColorOrder(expected.name, layout));
        assert(layout.bytesPerPixel == expected.bytesPerPixel);
        for (std::size_t i = 0; i < 4; ++i)
        {
            assert(layout.offsets[i] == expected.offsets[i]);
        }
    }

    assert(OutputPixelData::ParseColorOrder("GRB", layout));
    assert(layout.bytesPerPixel == 3);
    assert(layout.offsets[0] == 1 && layout.offsets[1] == 0 && layout.offsets[2] == 2);
    assert(OutputPixelData::ParseColorOrder("WRGB", layout));
    assert(layout.bytesPerPixel == 4);
    assert(layout.offsets[0] == 1 && layout.offsets[1] == 2);
    assert(layout.offsets[2] == 3 && layout.offsets[3] == 0);
    assert(!OutputPixelData::ParseColorOrder("grbwxyz", layout));
    assert(!OutputPixelData::ParseColorOrder(nullptr, layout));

    uint8_t gammaTable[256];
    OutputPixelData::BuildGammaTable(gammaTable, 1.0f, 100);
    assert(gammaTable[0] == 0 && gammaTable[128] == 128 && gammaTable[255] == 255);

    OutputPixelData::BuildGammaTable(gammaTable, 1.0f, 50);
    assert(gammaTable[0] == 0 && gammaTable[128] == 64 && gammaTable[255] == 128);

    OutputPixelData::BuildGammaTable(gammaTable, 2.0f, 100);
    assert(gammaTable[0] == 0 && gammaTable[128] == 64 && gammaTable[255] == 255);

    uint8_t previous = 0;
    for (uint16_t intensity = 0; intensity < 256; ++intensity)
    {
        assert(gammaTable[intensity] >= previous);
        previous = gammaTable[intensity];
    }
    OutputPixelData::BuildGammaTable(gammaTable, 2.2f, 0);
    for (uint8_t intensity : gammaTable)
    {
        assert(intensity == 0);
    }
}

void testPixelFrameGeneration()
{
    OutputPixelData::ColorLayout layout = {};
    assert(OutputPixelData::ParseColorOrder("grb", layout));

    uint8_t gammaTable[256];
    OutputPixelData::BuildGammaTable(gammaTable, 1.0f, 100);
    const uint8_t source[] = {10, 20, 30, 40, 50, 60};
    uint8_t output[6] = {};
    OutputPixelData::WriteChannels(
        output, sizeof(output), sizeof(output), source, 0, sizeof(source),
        gammaTable, 256, false, layout.bytesPerPixel, 1, 1, layout.offsets);
    const uint8_t expected[] = {20, 10, 30, 50, 40, 60};
    for (std::size_t i = 0; i < sizeof(expected); ++i)
    {
        assert(output[i] == expected[i]);
    }

    const uint8_t partialSource[] = {70, 80, 90};
    uint8_t partialOutput[6] = {};
    OutputPixelData::WriteChannels(
        partialOutput, sizeof(partialOutput), sizeof(partialOutput),
        partialSource, 3, sizeof(partialSource), gammaTable, 256,
        false, layout.bytesPerPixel, 1, 1, layout.offsets);
    const uint8_t expectedPartial[] = {0, 0, 0, 80, 70, 90};
    for (std::size_t i = 0; i < sizeof(expectedPartial); ++i)
    {
        assert(partialOutput[i] == expectedPartial[i]);
    }

    assert(OutputPixelData::ParseColorOrder("wrgb", layout));
    const uint8_t whiteSource[] = {10, 20, 30, 40};
    uint8_t whiteOutput[4] = {};
    OutputPixelData::WriteChannels(
        whiteOutput, sizeof(whiteOutput), sizeof(whiteOutput), whiteSource, 0, 4,
        gammaTable, 256, false, layout.bytesPerPixel, 1, 1, layout.offsets);
    const uint8_t expectedWhite[] = {40, 10, 20, 30};
    for (std::size_t i = 0; i < sizeof(expectedWhite); ++i)
    {
        assert(whiteOutput[i] == expectedWhite[i]);
    }

    assert(OutputPixelData::ParseColorOrder("rgb", layout));
    const uint8_t groupedSource[] = {11, 22, 33};
    uint8_t groupedOutput[6] = {};
    OutputPixelData::WriteChannels(
        groupedOutput, sizeof(groupedOutput), sizeof(groupedOutput), groupedSource, 0, 3,
        gammaTable, 256, false, layout.bytesPerPixel, 2, 1, layout.offsets);
    const uint8_t expectedGrouped[] = {11, 22, 33, 11, 22, 33};
    for (std::size_t i = 0; i < sizeof(expectedGrouped); ++i)
    {
        assert(groupedOutput[i] == expectedGrouped[i]);
    }

    const uint8_t zigzagSource[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    uint8_t zigzagOutput[12] = {};
    OutputPixelData::WriteChannels(
        zigzagOutput, sizeof(zigzagOutput), sizeof(zigzagOutput),
        zigzagSource, 0, sizeof(zigzagSource), gammaTable, 256,
        false, layout.bytesPerPixel, 1, 2, layout.offsets);
    const uint8_t expectedZigzag[] = {1, 2, 3, 4, 5, 6, 10, 11, 12, 7, 8, 9};
    for (std::size_t i = 0; i < sizeof(expectedZigzag); ++i)
    {
        assert(zigzagOutput[i] == expectedZigzag[i]);
    }

    const uint8_t invertedSource[] = {255, 128, 0};
    uint8_t invertedOutput[3] = {};
    OutputPixelData::WriteChannels(
        invertedOutput, sizeof(invertedOutput), sizeof(invertedOutput),
        invertedSource, 0, sizeof(invertedSource), gammaTable, 128,
        true, layout.bytesPerPixel, 1, 1, layout.offsets);
    assert(invertedOutput[0] == 128);
    assert(invertedOutput[1] == 191);
    assert(invertedOutput[2] == 255);

    uint8_t boundedOutput[] = {0, 0, 0xee};
    OutputPixelData::WriteChannels(
        boundedOutput, 2, 2, groupedSource, 0, 3, gammaTable,
        256, false, layout.bytesPerPixel, 1, 1, layout.offsets);
    assert(boundedOutput[0] == 11 && boundedOutput[1] == 22 && boundedOutput[2] == 0xee);

    uint8_t globallyBoundedOutput[] = {0, 0, 0xee};
    OutputPixelData::WriteChannels(
        globallyBoundedOutput, sizeof(globallyBoundedOutput), 2,
        groupedSource, 0, 3, gammaTable, 256, false,
        layout.bytesPerPixel, 1, 1, layout.offsets);
    assert(globallyBoundedOutput[0] == 11);
    assert(globallyBoundedOutput[1] == 22);
    assert(globallyBoundedOutput[2] == 0xee);
}
} // namespace

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testSaferStringConversions);
    RUN_TEST(testFseqLittleEndianConversions);
    RUN_TEST(testPixelColorOrderAndGamma);
    RUN_TEST(testPixelFrameGeneration);
    return UNITY_END();
}
