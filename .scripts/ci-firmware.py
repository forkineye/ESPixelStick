# Update firmware.json files
import json
import os

RELEASE = "ESPS_RELEASE"


def update_firmware_json(version_path, firmware_path, is_release):
    with open(version_path, "r") as file:
        version = file.readline().rstrip()

    with open(firmware_path, "r+") as file:
        data = json.load(file)
        if is_release:
            data["release"] = f"ESPixelStick {version}"
        else:
            data["release"] = f"ESPixelStick {version} (untested)"
        file.seek(0)
        json.dump(data, file)
        file.truncate()


def main():
    update_firmware_json(
        "dist/firmware/VERSION",
        "dist/firmware/firmware.json",
        RELEASE in os.environ,
    )


if __name__ == "__main__":
    main()
