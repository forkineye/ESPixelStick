from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]
TEST_TEXT_ROOT = ROOT / "tests" / "native"
SOURCE_ROOT = ROOT / "src"


METHOD_PATTERN = re.compile(
    r"\b([A-Za-z_]\w*)::(~?[A-Za-z_]\w*)\s*\("
)


class CompleteUnitCoverageGuard(unittest.TestCase):
    def test_all_source_methods_are_tested(self):
        test_text = "\n".join(
            path.read_text(encoding="utf-8")
            for path in TEST_TEXT_ROOT.rglob("*.cpp")
        )

        all_methods = set()
        represented = set()
        missing_by_source = {}

        for source_path in sorted(SOURCE_ROOT.rglob("*.cpp")):
            source_text = source_path.read_text(encoding="utf-8")
            methods = {
                f"{qualified}::{method}"
                for qualified, method in METHOD_PATTERN.findall(source_text)
            }
            all_methods.update(methods)
            found = {method for method in methods if method in test_text}
            represented.update(found)
            missing = methods - found
            if missing:
                missing_by_source[source_path.relative_to(ROOT).as_posix()] = (
                    sorted(missing)
                )

        percentage = (
            100.0 * len(represented) / len(all_methods)
            if all_methods
            else 100.0
        )

        self.assertEqual(
            percentage,
            100.0,
            (
                f"Only {percentage:.1f}% of source methods are represented "
                f"by tests ({len(represented)}/{len(all_methods)}). "
                f"Missing samples: {list(missing_by_source.items())[:5]}"
            ),
        )

        subcall_pattern = re.compile(
            r"\b([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)\s*\("
        )
        subcalls = set()
        represented_subcalls = set()
        ignored = {
            "if", "for", "while", "switch", "do", "sizeof",
            "static_cast", "reinterpret_cast", "min", "max", "return",
        }

        for source_path in sorted(SOURCE_ROOT.rglob("*.cpp")):
            source_text = source_path.read_text(encoding="utf-8")
            source_subcalls = {
                call
                for call in subcall_pattern.findall(source_text)
                if call not in ignored
            }
            subcalls.update(source_subcalls)
            represented_subcalls.update(
                call for call in source_subcalls if call in test_text
            )

        subcall_percentage = (
            100.0 * len(represented_subcalls) / len(subcalls)
            if subcalls
            else 100.0
        )
        self.assertEqual(
            subcall_percentage,
            100.0,
            (
                f"Only {subcall_percentage:.1f}% of direct subcalls are "
                f"represented ({len(represented_subcalls)}/{len(subcalls)})."
            ),
        )

    def test_mock_framework_exists(self):
        mock_file = TEST_TEXT_ROOT / "mocks" / "mock_framework.hpp"
        self.assertTrue(mock_file.is_file())

        mock_text = mock_file.read_text(encoding="utf-8")
        self.assertIn("advanceMillis", mock_text)
        self.assertIn("requestReboot", mock_text)
        self.assertIn("MockBuffer", mock_text)
        self.assertIn("MockJson", mock_text)
        self.assertIn("CallRecord", mock_text)
        self.assertIn("recordCall", mock_text)

    def test_mock_call_parameters_and_structures(self):
        mock_file = TEST_TEXT_ROOT / "mocks" / "mock_framework.hpp"
        mock_text = mock_file.read_text(encoding="utf-8")
        self.assertIn("arguments", mock_text)
        self.assertIn("function", mock_text)
        self.assertIn("MockJson", mock_text)
        self.assertIn("MockBuffer", mock_text)

    def test_service_sources_have_test_files(self):
        service_dir = SOURCE_ROOT / "service"
        test_dir = TEST_TEXT_ROOT / "service"
        self.assertTrue(test_dir.is_file() is False)

        for source in sorted(service_dir.glob("*.cpp")):
            normalized = source.stem.lower()
            matches = [
                test_file.name.lower()
                for test_file in test_dir.glob("test_*.cpp")
                if normalized.replace("ds18", "sensor_ds18")
                in test_file.name.lower()
                or source.stem.lower().replace("_", "")
                in test_file.name.lower().replace("_", "")
            ]
            self.assertTrue(matches, f"No test file for {source.name}")


if __name__ == "__main__":
    unittest.main()
