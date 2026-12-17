from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[2]
SOURCE_DIR = ROOT / "src" / "output"
TEST_DIR = ROOT / "tests" / "native" / "output"


def snake_case(name):
    name = re.sub(r"([a-zA-Z0-9])([A-Z])", r"\1_\2", name)
    name = re.sub(r"([A-Z]+)([A-Z][a-z])", r"\1_\2", name)
    return name.lower().replace("__", "_")


class OutputMgrUnitCoverageTests(unittest.TestCase):
    def test_every_output_source_has_one_test_file(self):
        sources = sorted(SOURCE_DIR.glob("*.cpp"))
        self.assertEqual(48, len(sources))

        test_files = sorted(TEST_DIR.glob("test_*.cpp"))
        self.assertEqual(48, len(test_files))

        for source in sources:
            source_marker = source.stem
            matching = [
                test_file
                for test_file in test_files
                if source_marker in test_file.read_text(encoding="utf-8")
                or source_marker.removeprefix("Output").lower()
                in test_file.read_text(encoding="utf-8").lower()
            ]
            if source.stem in ("OutputRmtV4", "OutputRmtV5"):
                matching = [
                    test_file
                    for test_file in test_files
                    if "rmt_v4" in test_file.name or "rmt_v5" in test_file.name
                ]
            self.assertTrue(matching, f"No test file found for {source.name}")
            for test_file in matching:
                self.assertIn("RUN_TEST", test_file.read_text(encoding="utf-8"))

    def test_output_test_count_matches_source_count(self):
        sources = list(SOURCE_DIR.glob("*.cpp"))
        tests = list(TEST_DIR.glob("test_*.cpp"))
        self.assertEqual(len(sources), len(tests))

    def test_output_sources_are_referenced_by_test_contracts(self):
        test_contents = "\n".join(
            test_file.read_text(encoding="utf-8")
            for test_file in TEST_DIR.glob("test_*.cpp")
        )

        for source in sorted(SOURCE_DIR.glob("*.cpp")):
            stem = source.stem
            self.assertTrue(
                stem in test_contents
                or stem.removeprefix("Output").lower() in test_contents.lower(),
                f"{stem} is not referenced by an output test",
            )

    def test_output_tests_are_unique(self):
        test_files = list(TEST_DIR.glob("test_*.cpp"))
        names = [test_file.name for test_file in test_files]
        self.assertEqual(len(names), len(set(names)))


if __name__ == "__main__":
    unittest.main()
