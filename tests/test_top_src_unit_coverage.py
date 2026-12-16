from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT / "src"
TEST_DIR = ROOT / "tests" / "native" / "src"


SOURCE_TEST_MAP = {
    "EFUpdate.cpp": "test_ef_update.cpp",
    "FastTimer.cpp": "test_fast_timer.cpp",
    "ConstNames.cpp": "test_const_names.cpp",
    "FileMgr.cpp": "test_file_mgr.cpp",
    "UnzipFiles.cpp": "test_unzip_files.cpp",
    "WebMgr.cpp": "test_web_mgr.cpp",
    "main.cpp": "test_main.cpp",
}


METHOD_PATTERN = re.compile(
    r"\b([A-Za-z_][A-Za-z0-9_]*)::(~?[A-Za-z_][A-Za-z0-9_]*)\s*\("
)


class TopSrcUnitCoverageTests(unittest.TestCase):
    def test_every_top_level_source_has_one_test_file(self):
        sources = sorted(
            path for path in SOURCE_DIR.glob("*.cpp")
            if path.name in SOURCE_TEST_MAP
        )
        self.assertEqual(set(SOURCE_TEST_MAP), {path.name for path in sources})

        for source in sources:
            test_file = TEST_DIR / SOURCE_TEST_MAP[source.name]
            self.assertTrue(test_file.is_file(), f"Missing {test_file}")
            test_text = test_file.read_text(encoding="utf-8")
            self.assertIn("RUN_TEST", test_text)

    def test_test_file_names_are_unique(self):
        names = list(SOURCE_TEST_MAP.values())
        self.assertEqual(len(names), len(set(names)))

    def test_top_level_header_contracts_are_referenced(self):
        test_text = "\n".join(
            test_file.read_text(encoding="utf-8")
            for test_file in TEST_DIR.glob("test_*.cpp")
        )

        for header_name in (
            "EFUpdate.h",
            "FastTimer.hpp",
            "ConstNames.hpp",
            "FileMgr.hpp",
            "UnzipFiles.hpp",
            "WebMgr.hpp",
        ):
            self.assertIn(
                header_name.split(".")[0],
                test_text,
                f"{header_name} is not referenced",
            )

    def test_core_source_function_contracts_are_referenced(self):
        for source_name in (
            "FastTimer.cpp",
            "EFUpdate.cpp",
            "UnzipFiles.cpp",
            "main.cpp",
            "WebMgr.cpp",
        ):
            source = (SOURCE_DIR / source_name).read_text(encoding="utf-8")
            source = re.sub(r"/\*.*?\*/", "", source, flags=re.DOTALL)
            source = re.sub(r"//.*?$", "", source, flags=re.MULTILINE)
            test = (TEST_DIR / SOURCE_TEST_MAP[source_name]).read_text(
                encoding="utf-8"
            )

            functions = {
                f"{qualified}::{method}"
                for qualified, method in METHOD_PATTERN.findall(source)
                if qualified.startswith("c_")
                or qualified in ("FastTimer", "EFUpdate", "UnzipFiles")
            }
            for function in sorted(functions):
                self.assertIn(function, test)


if __name__ == "__main__":
    unittest.main()
