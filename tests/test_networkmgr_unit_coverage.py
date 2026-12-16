from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]
SOURCE_DIR = ROOT / "src" / "network"
HEADER_DIR = ROOT / "include" / "network"
TEST_DIR = ROOT / "tests" / "native" / "network"


SOURCE_TEST_MAP = {
    "ApCredentials.cpp": "test_ap_credentials.cpp",
    "NetworkMgr.cpp": "test_network_mgr.cpp",
    "EthernetDriver.cpp": "test_ethernet_driver.cpp",
    "WiFiDriver.cpp": "test_wifi_driver.cpp",
}


FUNCTION_PATTERN = re.compile(
    r"(?:^|\n)\s*(?:[A-Za-z_][\w:<>, *&]*\s+)?"
    r"([c|f]_[A-Za-z0-9_]+::(?:~?[A-Za-z0-9_]+))\s*\("
)


class NetworkMgrUnitCoverageTests(unittest.TestCase):
    def test_every_network_source_has_one_test_file(self):
        sources = sorted(SOURCE_DIR.glob("*.cpp"))
        self.assertEqual(set(SOURCE_TEST_MAP), {source.name for source in sources})

        for source in sources:
            test_file = TEST_DIR / SOURCE_TEST_MAP[source.name]
            self.assertTrue(test_file.is_file(), f"Missing {test_file}")
            self.assertIn(
                "RUN_TEST",
                test_file.read_text(encoding="utf-8"),
                f"{test_file.name} does not register Unity tests",
            )

    def test_every_network_source_function_is_in_its_test_contract(self):
        for source_name, test_name in SOURCE_TEST_MAP.items():
            source = (SOURCE_DIR / source_name).read_text(encoding="utf-8")
            test = (TEST_DIR / test_name).read_text(encoding="utf-8")
            functions = sorted(set(FUNCTION_PATTERN.findall(source)))

            self.assertTrue(functions, f"No functions found in {source_name}")
            missing = [
                function
                for function in functions
                if function not in test
            ]
            self.assertFalse(
                missing,
                f"{test_name} missing source function contracts: {missing}",
            )

    def test_every_network_header_is_referenced(self):
        test_contents = "\n".join(
            test_file.read_text(encoding="utf-8")
            for test_file in TEST_DIR.glob("test_*.cpp")
        )

        for header in sorted(HEADER_DIR.glob("*")):
            if header.is_file():
                self.assertIn(
                    header.stem,
                    test_contents,
                    f"{header.name} is not referenced by a NetworkMgr test",
                )

    def test_test_files_are_unique(self):
        test_names = list(SOURCE_TEST_MAP.values())
        self.assertEqual(len(test_names), len(set(test_names)))


if __name__ == "__main__":
    unittest.main()
