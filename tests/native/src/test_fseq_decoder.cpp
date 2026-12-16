#include "src_test.hpp"

void testFseqDecoderSourceContract()
{
    const std::string source = readSrcProjectFile("src/FseqDecoder.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"FseqDecoderRun", "InflateZlibRegion", "ZstdFrame", "CompressedBlock",
         "FSQ_ROM8", "FSQ_ROM16", "FSQ_ROM32"}));
}

void testFseqDecoderFlashTableAccessContract()
{
    // On the ESP8266 the decoder tables live in flash and are read through these accessors. They sit on
    // preprocessor lines, which the generated contract does not scan, so they are named here.
    const std::string source = readSrcProjectFile("src/FseqDecoder.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"pgm_read_byte", "pgm_read_word", "pgm_read_dword"}));
}

void testFseqDecoderHeaderContract()
{
    const std::string header = readSrcProjectFile("include/FseqDecoder.hpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(header,
        {"class c_FseqDecoderIo", "FseqDecoderConfig_t", "FseqDecoderStats_t", "FseqDecoderRun"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testFseqDecoderSourceContract);
    RUN_TEST(testFseqDecoderFlashTableAccessContract);
    RUN_TEST(testFseqDecoderHeaderContract);
    return UNITY_END();
}
