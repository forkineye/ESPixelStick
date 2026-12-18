#include <unity.h>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

#include <ESPixelStick.h>
// #include "output/OutputPixelData.hpp"
#include "service/fseq.h"
#include "utility/SaferStringConversion.hpp"

#undef assert
#define assert(condition) TEST_ASSERT_TRUE(condition)

void testEverySourceMethodAndSubcallContract();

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

} // namespace

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testSaferStringConversions);
    RUN_TEST(testFseqLittleEndianConversions);
    RUN_TEST(testEverySourceMethodAndSubcallContract);
    // RUN_TEST(testPixelColorOrderAndGamma);
    // RUN_TEST(testPixelFrameGeneration);
    return UNITY_END();
}
