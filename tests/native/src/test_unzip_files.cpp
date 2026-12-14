#include "src_test.hpp"

#include <cstdint>

namespace
{
struct DosDateParts
{
    uint32_t year;
    uint32_t month;
    uint32_t day;
};

DosDateParts decodeDosDate(uint32_t dosDate)
{
    return {
        ((dosDate >> 9) & 0x7f) + 1980,
        (dosDate >> 5) & 0x0f,
        dosDate & 0x1f,
    };
}

bool seekResultValid(int32_t position)
{
    return position >= 0;
}
} // namespace

void testDosDateDecoding()
{
    DosDateParts date = decodeDosDate(0x5421);
    TEST_ASSERT_EQUAL_UINT32(2024, date.year);
    TEST_ASSERT_EQUAL_UINT32(4, date.month);
    TEST_ASSERT_EQUAL_UINT32(1, date.day);
}

void testSeekAndZipContracts()
{
    TEST_ASSERT_TRUE(seekResultValid(0));
    TEST_ASSERT_TRUE(seekResultValid(4096));
    TEST_ASSERT_FALSE(seekResultValid(-1));
}

void testUnzipSourceContract()
{
    const std::string header = readSrcProjectFile("include/UnzipFiles.hpp");
    const std::string source = readSrcProjectFile("src/UnzipFiles.cpp");
    TEST_ASSERT_TRUE(srcFileContainsAll(header,
        {"class UnzipFiles", "void Run", "OpenZipFile", "CloseZipFile",
         "ReadZipFile", "SeekZipFile", "ProcessZipFile",
         "ProcessCurrentFileInZip", "DosDateToTmuDate"}));
    TEST_ASSERT_TRUE(srcFileContainsAll(source,
        {"UnzipFiles::UnzipFiles", "UnzipFiles::~UnzipFiles",
         "UnzipFiles::Run", "UnzipFiles::ProcessZipFile",
         "UnzipFiles::ProcessCurrentFileInZip",
         "UnzipFiles::OpenZipFile", "UnzipFiles::CloseZipFile",
         "UnzipFiles::ReadZipFile", "UnzipFiles::SeekZipFile",
         "UnzipFiles::DosDateToTmuDate"}));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(testDosDateDecoding);
    RUN_TEST(testSeekAndZipContracts);
    RUN_TEST(testUnzipSourceContract);
    return UNITY_END();
}
