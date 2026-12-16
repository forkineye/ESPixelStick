from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[2]
SOURCE_DIR = ROOT / "src" / "input"
HEADER_DIR = ROOT / "include" / "input"
TEST_DIR = ROOT / "tests" / "native" / "input"


TEST_FILE_NAMES = {
    "externalInput.cpp": "test_external_input.cpp",
    "InputAlexa.cpp": "test_input_alexa.cpp",
    "InputArtnet.cpp": "test_input_artnet.cpp",
    "InputCommon.cpp": "test_input_common.cpp",
    "InputDDP.cpp": "test_input_ddp.cpp",
    "InputDisabled.cpp": "test_input_disabled.cpp",
    "InputE131.cpp": "test_input_e131.cpp",
    "InputEffectEngine.cpp": "test_input_effect_engine.cpp",
    "InputFPPRemote.cpp": "test_input_fpp_remote.cpp",
    "InputFPPRemotePlayEffect.cpp": "test_input_fpp_play_effect.cpp",
    "InputFPPRemotePlayEffectFsm.cpp": "test_input_fpp_play_effect_fsm.cpp",
    "InputFPPRemotePlayFile.cpp": "test_input_fpp_play_file.cpp",
    "InputFPPRemotePlayFileFsm.cpp": "test_input_fpp_play_file_fsm.cpp",
    "InputFPPRemotePlayItem.cpp": "test_input_fpp_play_item.cpp",
    "InputFPPRemotePlayList.cpp": "test_input_fpp_play_list.cpp",
    "InputFPPRemotePlayListFsm.cpp": "test_input_fpp_play_list_fsm.cpp",
    "InputMQTT.cpp": "test_input_mqtt.cpp",
    "InputMgr.cpp": "test_inputmgr.cpp",
}


class InputMgrUnitCoverageTests(unittest.TestCase):
    def test_every_input_source_has_its_own_test_file(self):
        for source in sorted(SOURCE_DIR.glob("*.cpp")):
            expected = TEST_FILE_NAMES[source.name]
            test_file = TEST_DIR / expected
            self.assertTrue(test_file.is_file(), f"Missing {test_file}")
            self.assertIn(
                "RUN_TEST",
                test_file.read_text(encoding="utf-8"),
                f"{test_file.name} does not register a Unity test",
            )

    def test_every_input_source_and_header_is_referenced(self):
        test_contents = "\n".join(
            path.read_text(encoding="utf-8")
            for path in TEST_DIR.glob("test_*.cpp")
        )

        for source in sorted(SOURCE_DIR.glob("*.cpp")):
            self.assertIn(source.stem, test_contents)

        for header in sorted(HEADER_DIR.glob("*")):
            if header.is_file():
                self.assertIn(header.stem, test_contents)

    def test_mapped_test_files_exist_and_are_unique(self):
        test_names = list(TEST_FILE_NAMES.values())
        self.assertEqual(len(test_names), len(set(test_names)))

        for test_name in test_names:
            self.assertTrue((TEST_DIR / test_name).is_file(), test_name)


if __name__ == "__main__":
    unittest.main()
