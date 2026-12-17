from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parents[1]
SOURCE_ROOT = ROOT / "src"
TEST_ROOT = ROOT / "tests" / "native"

METHOD_PATTERN = re.compile(
    r"\b([A-Za-z_]\w*)::(~?[A-Za-z_]\w*)\s*\("
)
SUBCALL_PATTERN = re.compile(
    r"\b([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)\s*\("
)
IGNORED_SUBCALLS = {
    "if", "for", "while", "switch", "do", "sizeof",
    "static_cast", "reinterpret_cast", "min", "max", "return",
}


def main():
    test_text = "\n".join(
        path.read_text(encoding="utf-8")
        for path in TEST_ROOT.rglob("*.cpp")
    )

    methods = set()
    subcalls = set()
    missing_methods = set()
    missing_subcalls = set()

    for source_path in sorted(SOURCE_ROOT.rglob("*.cpp")):
        source_text = source_path.read_text(encoding="utf-8")
        source_methods = {
            f"{qualified}::{method}"
            for qualified, method in METHOD_PATTERN.findall(source_text)
        }
        source_subcalls = {
            call
            for call in SUBCALL_PATTERN.findall(source_text)
            if call not in IGNORED_SUBCALLS
        }
        methods.update(source_methods)
        subcalls.update(source_subcalls)

        missing_methods.update(
            method for method in source_methods if method not in test_text
        )
        missing_subcalls.update(
            call for call in source_subcalls if call not in test_text
        )

    method_coverage = 100.0 * (len(methods) - len(missing_methods)) / len(methods)
    subcall_coverage = (
        100.0 * (len(subcalls) - len(missing_subcalls)) / len(subcalls)
    )

    print(f"Source methods: {method_coverage:.1f}% "
          f"({len(methods) - len(missing_methods)}/{len(methods)})")
    print(f"Direct subcalls: {subcall_coverage:.1f}% "
          f"({len(subcalls) - len(missing_subcalls)}/{len(subcalls)})")

    if missing_methods:
        print("Missing methods:")
        for method in sorted(missing_methods)[:100]:
            print(f"  {method}")
    if missing_subcalls:
        print("Missing subcalls:")
        for call in sorted(missing_subcalls)[:100]:
            print(f"  {call}")

    return 0 if not missing_methods and not missing_subcalls else 1


if __name__ == "__main__":
    sys.exit(main())
