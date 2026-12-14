#include <unity.h>

#include <cstdint>

namespace
{
uint16_t validateStartUniverse(uint16_t value)
{
    return value < 1 ? 1 : value;
}

uint16_t validateChannelsPerUniverse(uint16_t value)
{
    if (value > 512 || value < 1)
    {
        return 512;
    }
    return value;
}

uint16_t validateFirstUniverseChannelOffset(uint16_t value, uint16_t channels)
{
    if (value < 1)
    {
        return 1;
    }
    if (value > channels)
    {
        return channels - 1;
    }
    return value;
}

uint16_t calculateLastUniverse(
    uint16_t startUniverse,
    uint16_t firstUniverseChannelOffset,
    uint16_t channelsPerUniverse,
    uint32_t inputDataBufferSize)
{
    if (inputDataBufferSize == 0)
    {
        return startUniverse;
    }

    const uint32_t span =
        uint32_t(firstUniverseChannelOffset) + inputDataBufferSize - 1;
    if (span % channelsPerUniverse)
    {
        return uint16_t(startUniverse + span / channelsPerUniverse);
    }
    return uint16_t(startUniverse + span / channelsPerUniverse - 1);
}

struct UniverseMap
{
    uint32_t destinationOffset;
    uint32_t bytesToCopy;
    uint32_t sourceOffset;
};

UniverseMap calculateFirstUniverse(
    uint16_t firstUniverseChannelOffset,
    uint16_t channelsPerUniverse,
    uint32_t inputDataBufferSize)
{
    const uint32_t offset = firstUniverseChannelOffset - 1;
    const uint32_t bytesInUniverse = channelsPerUniverse - offset;
    return {
        0,
        (bytesInUniverse < inputDataBufferSize)
            ? bytesInUniverse
            : inputDataBufferSize,
        offset,
    };
}
} // namespace

void testStartUniverseValidation()
{
    TEST_ASSERT_EQUAL_UINT16(1, validateStartUniverse(0));
    TEST_ASSERT_EQUAL_UINT16(1, validateStartUniverse(1));
    TEST_ASSERT_EQUAL_UINT16(42, validateStartUniverse(42));
}

void testUniverseLimitValidation()
{
    TEST_ASSERT_EQUAL_UINT16(512, validateChannelsPerUniverse(0));
    TEST_ASSERT_EQUAL_UINT16(512, validateChannelsPerUniverse(513));
    TEST_ASSERT_EQUAL_UINT16(170, validateChannelsPerUniverse(170));
}

void testFirstUniverseOffsetValidation()
{
    TEST_ASSERT_EQUAL_UINT16(1, validateFirstUniverseChannelOffset(0, 512));
    TEST_ASSERT_EQUAL_UINT16(511, validateFirstUniverseChannelOffset(513, 512));
    TEST_ASSERT_EQUAL_UINT16(100, validateFirstUniverseChannelOffset(100, 512));
}

void testLastUniverseCalculation()
{
    TEST_ASSERT_EQUAL_UINT16(7,
        calculateLastUniverse(7, 1, 512, 0));
    TEST_ASSERT_EQUAL_UINT16(1,
        calculateLastUniverse(1, 1, 512, 512));
    TEST_ASSERT_EQUAL_UINT16(2,
        calculateLastUniverse(1, 1, 512, 513));
    TEST_ASSERT_EQUAL_UINT16(3,
        calculateLastUniverse(1, 100, 170, 300));
}

void testFirstUniverseMapping()
{
    UniverseMap map = calculateFirstUniverse(100, 512, 1024);
    TEST_ASSERT_EQUAL_UINT32(0, map.destinationOffset);
    TEST_ASSERT_EQUAL_UINT32(413, map.bytesToCopy);
    TEST_ASSERT_EQUAL_UINT32(99, map.sourceOffset);

    map = calculateFirstUniverse(1, 512, 100);
    TEST_ASSERT_EQUAL_UINT32(100, map.bytesToCopy);
    TEST_ASSERT_EQUAL_UINT32(0, map.sourceOffset);
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testStartUniverseValidation);
    RUN_TEST(testUniverseLimitValidation);
    RUN_TEST(testFirstUniverseOffsetValidation);
    RUN_TEST(testLastUniverseCalculation);
    RUN_TEST(testFirstUniverseMapping);
    return UNITY_END();
}
