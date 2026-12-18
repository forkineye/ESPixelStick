import importlib.util
import json
from pathlib import Path
import tempfile
import unittest


SCRIPT_PATH = Path(__file__).resolve().parents[1] / ".scripts" / "ci-firmware.py"
SPEC = importlib.util.spec_from_file_location("ci_firmware", SCRIPT_PATH)
CI_FIRMWARE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CI_FIRMWARE)


class UpdateFirmwareJsonTests(unittest.TestCase):
    def setUp(self):
        self.temp_dir = tempfile.TemporaryDirectory()
        self.version_path = Path(self.temp_dir.name) / "VERSION"
        self.firmware_path = Path(self.temp_dir.name) / "firmware.json"
        self.version_path.write_text("4.0-ci123\n", encoding="utf-8")
        self.firmware_path.write_text(
            json.dumps({"existing": "value", "release": "old"}),
            encoding="utf-8",
        )

    def tearDown(self):
        self.temp_dir.cleanup()

    def test_release_metadata_uses_version_and_preserves_fields(self):
        CI_FIRMWARE.update_firmware_json(
            self.version_path, self.firmware_path, is_release=True
        )

        self.assertEqual(
            json.loads(self.firmware_path.read_text(encoding="utf-8")),
            {"existing": "value", "release": "ESPixelStick 4.0-ci123"},
        )

    def test_non_release_metadata_marks_build_untested(self):
        CI_FIRMWARE.update_firmware_json(
            self.version_path, self.firmware_path, is_release=False
        )

        self.assertEqual(
            json.loads(self.firmware_path.read_text(encoding="utf-8")),
            {"existing": "value", "release": "ESPixelStick 4.0-ci123 (untested)"},
        )


if __name__ == "__main__":
    unittest.main()
