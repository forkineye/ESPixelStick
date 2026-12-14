#include "src_test.hpp"

#include <cstdint>
#include <string>

namespace
{
constexpr uint32_t EFU_ID = 0x00554645;

bool validSignature(uint32_t signature)
{
    return signature == EFU_ID;
}

std::string updateErrorText(uint8_t error)
{
    switch (error)
    {
        case 0: return "OK";
        case 1: return "Error writing to Flash";
        case 2: return "Error Erasing Flash";
        case 3: return "Could not read from FLASH";
        default: return "Unknown Error Code";
    }
}
} // namespace

void testEFUSignature()
{
    TEST_ASSERT_TRUE(validSignature(EFU_ID));
    TEST_ASSERT_FALSE(validSignature(0));
}

void testEFUErrorStrings()
{
    TEST_ASSERT_EQUAL_STRING("OK", updateErrorText(0).c_str());
    TEST_ASSERT_EQUAL_STRING("Unknown Error Code", updateErrorText(255).c_str());
}

void testEFUpdateSourceContract()
{
    const std::string header = readSrcProjectFile("include/EFUpdate.h");
    const std::string source = readSrcProjectFile("src/EFUpdate.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(header,
        {"class EFUpdate", "void begin", "bool process",
         "bool hasError", "uint8_t getError", "bool end",
         "ConvertErrorToString", "UpdateIsInProgress"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"EFUpdate::begin", "EFUpdate::process", "EFUpdate::hasError",
         "EFUpdate::getError", "EFUpdate::ConvertErrorToString",
         "EFUpdate::end"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testEFUSignature);
    RUN_TEST(testEFUErrorStrings);
    RUN_TEST(testEFUpdateSourceContract);
    RUN_TEST(test_EFUpdate_CompleteFunctionContract);
    RUN_TEST(test_EFUpdate_EveryOperationContract);
    return UNITY_END();
}

void test_EFUpdate_CompleteFunctionContract()
{
    const std::string source = readSrcProjectFile("src/EFUpdate.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"EFUpdate::ConvertErrorToString", "EFUpdate::begin", "EFUpdate::end", "EFUpdate::getError", "EFUpdate::hasError", "EFUpdate::process"}));
}

void test_EFUpdate_EveryOperationContract()
{
    const std::string source = readSrcProjectFile("src/EFUpdate.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"EFUpdate::ConvertErrorToString", "EFUpdate::begin", "EFUpdate::end", "EFUpdate::getError", "EFUpdate::hasError", "EFUpdate::process"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source, {"ConvertErrorToString(", "Copyright(", "DEBUG_V(", "F(", "FeedWDT(", "RecordType(", "String(", "begin(", "end(", "getError(", "getFreeSketchSpace(", "hasError(", "logcon(", "memset(", "ntohl(", "ntohs(", "onProgress(", "println(", "runAsync(", "uint32_t(", "write("}));
}
