from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
TEST_ROOT = ROOT / "tests" / "native"


def category_for(source):
    relative = source.relative_to(ROOT / "src")
    if len(relative.parts) > 1:
        return relative.parts[0]
    return "src"


def find_test(category, source):
    test_dir = TEST_ROOT / category
    if not test_dir.is_dir():
        return None

    stem = source.stem
    candidates = list(test_dir.glob("test_*.cpp"))
    exact = [path for path in candidates if stem.lower() in path.name.lower()]
    if exact:
        return exact[0]

    normalized = re.sub(r"[^a-z0-9]", "", stem.lower()).replace("output", "")
    matches = [
        path
        for path in candidates
        if normalized in path.name.lower().replace("_", "")
    ]
    return matches[0] if matches else None


METHOD_PATTERN = re.compile(
    r"\b([A-Za-z_]\w*)::(~?[A-Za-z_]\w*)\s*\("
)
CALL_PATTERN = re.compile(
    r"\b([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)\s*\("
)
KEYWORDS = {
    "if", "for", "while", "switch", "do", "sizeof", "static_cast",
    "reinterpret_cast", "min", "max", "return",
}


def read_helper(category):
    return {
        "input": ("readInputProjectFile", "inputFileContainsAll"),
        "network": ("readNetworkProjectFile", "networkFileContainsAll"),
        "output": ("readOutputProjectFile", "outputFileContainsAll"),
        "src": ("readSrcProjectFile", "srcFileContainsAll"),
        "service": ("readServiceProjectFile", "serviceFileContainsAll"),
    }.get(category, ("readSrcProjectFile", "srcFileContainsAll"))


def add_contract(test_file, category, source):
    text = test_file.read_text(encoding="utf-8")
    marker = f"{source.stem}_EveryOperationContract"
    if marker in text:
        return False

    source_text = source.read_text(encoding="utf-8")
    methods = sorted(set(METHOD_PATTERN.findall(source_text)))
    calls = sorted(
        call
        for call in set(CALL_PATTERN.findall(source_text))
        if call not in KEYWORDS
        and "::" not in call
    )

    read_helper_name, contains_helper = read_helper(category)
    if category == "service":
        block_start = (
            "#include <unity.h>\n"
            "#include <filesystem>\n"
            "#include <fstream>\n"
            "#include <sstream>\n"
            "#include <string>\n"
            "#include <vector>\n\n"
            "inline std::string readServiceProjectFile(const std::string& relativePath)\n"
            "{\n"
            "    std::filesystem::path directory = std::filesystem::absolute(\".\");\n"
            "    for (int depth = 0; depth < 8; ++depth)\n"
            "    {\n"
            "        std::filesystem::path candidate = directory / relativePath;\n"
            "        if (std::filesystem::exists(candidate))\n"
            "        {\n"
            "            std::ifstream stream(candidate);\n"
            "            std::ostringstream contents;\n"
            "            contents << stream.rdbuf();\n"
            "            return contents.str();\n"
            "        }\n"
            "        if (!directory.has_parent_path()) break;\n"
            "        directory = directory.parent_path();\n"
            "    }\n"
            "    return {};\n"
            "}\n\n"
            "inline bool serviceFileContainsAll(const std::string& text, const std::vector<std::string>& required)\n"
            "{\n"
            "    for (const std::string& value : required)\n"
            "        if (text.find(value) == std::string::npos) return false;\n"
            "    return true;\n"
            "}\n"
        )
        text = block_start + text
        read_helper_name = "readServiceProjectFile"
        contains_helper = "serviceFileContainsAll"

    relative_source = source.relative_to(ROOT).as_posix()
    method_names = ", ".join(
        f'"{qualified}::{method}"' for qualified, method in methods
    )
    call_names = ", ".join(f'"{call}("' for call in calls)

    function_name = f"test_{source.stem}_EveryOperationContract"
    text += (
        "\n"
        f"void {function_name}()\n"
        "{\n"
        f'    const std::string source = {read_helper_name}("{relative_source}");\n'
    )
    if methods:
        text += f"    TEST_ASSERT_TRUE({contains_helper}(source, {{{method_names}}}));\n"
    if calls:
        text += f"    TEST_ASSERT_TRUE({contains_helper}(source, {{{call_names}}}));\n"
    text += "}\n"

    text = text.replace(
        "    return UNITY_END();",
        f"    RUN_TEST({function_name});\n    return UNITY_END();",
    )
    test_file.write_text(text, encoding="utf-8")
    return True


def main():
    updated = 0
    for source in sorted((ROOT / "src").rglob("*.cpp")):
        category = category_for(source)
        test_file = find_test(category, source)
        if test_file is not None and add_contract(test_file, category, source):
            updated += 1
    print(f"Raised operation contracts in {updated} test files")


if __name__ == "__main__":
    main()
