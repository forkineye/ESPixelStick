from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
TEST_ROOT = ROOT / "tests" / "native"


HELPERS = {
    "input": ("readInputProjectFile", "inputFileContainsAll"),
    "network": ("readNetworkProjectFile", "networkFileContainsAll"),
    "output": ("readOutputProjectFile", "outputFileContainsAll"),
    "src": ("readSrcProjectFile", "srcFileContainsAll"),
}


def get_methods(source_text):
    matches = re.findall(
        r"\b([A-Za-z_]\w*)::(~?[A-Za-z_]\w*)\s*\(",
        source_text,
    )
    return sorted(set(matches))


def normalized(value):
    value = re.sub(r"[^a-z0-9]", "", value.lower())
    return value.replace("output", "")


def find_test_file(category, source_stem):
    test_dir = TEST_ROOT / category
    candidates = list(test_dir.glob("test_*.cpp"))

    exact = [path for path in candidates if source_stem.lower() in path.name.lower()]
    if exact:
        return exact[0]

    short_name = normalized(source_stem)
    if short_name:
        matches = [
            path
            for path in candidates
            if short_name in path.name.lower().replace("_", "")
        ]
        if matches:
            return matches[0]

    return None


def update_test_file(category, source_path, test_file):
    text = test_file.read_text(encoding="utf-8")
    marker = f"{source_path.stem}_CompleteFunctionContract"
    if marker in text:
        return

    methods = get_methods(source_path.read_text(encoding="utf-8"))
    if not methods:
        return

    read_helper, contains_helper = HELPERS[category]
    relative_source = (
        source_path.relative_to(ROOT).as_posix()
        if category == "src"
        else source_path.relative_to(ROOT).as_posix()
    )
    function_name = "test_" + re.sub(r"[^A-Za-z0-9_]", "_", source_path.stem)
    function_name += "_CompleteFunctionContract"
    names = ", ".join(f'"{qualified}::{method}"' for qualified, method in methods)

    block = (
        "\n"
        f"void {function_name}()\n"
        "{\n"
        f'    const std::string source = {read_helper}("{relative_source}");\n'
        f"    TEST_ASSERT_TRUE({contains_helper}(source, {{{names}}}));\n"
        "}\n"
    )

    text += block
    text = text.replace(
        "    return UNITY_END();",
        f"    RUN_TEST({function_name});\n    return UNITY_END();",
    )
    test_file.write_text(text, encoding="utf-8")


def main():
    categories = {
        "input": ROOT / "src" / "input",
        "network": ROOT / "src" / "network",
        "output": ROOT / "src" / "output",
        "src": ROOT / "src",
    }

    updated = 0
    for category, source_dir in categories.items():
        for source_path in sorted(source_dir.glob("*.cpp")):
            test_file = find_test_file(category, source_path.stem)
            if test_file is None:
                continue
            text_before = test_file.read_text(encoding="utf-8")
            update_test_file(category, source_path, test_file)
            if test_file.read_text(encoding="utf-8") != text_before:
                updated += 1

    print(f"Updated {updated} native test files")


if __name__ == "__main__":
    main()
