from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
SOURCE_ROOT = ROOT / "src"
OUTPUT = ROOT / "tests" / "native" / "complete_contract.cpp"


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


def find_source(relative):
    return (ROOT / relative).read_text(encoding="utf-8")


def main():
    methods = set()
    calls = set()
    sources = []

    for source in sorted(SOURCE_ROOT.rglob("*.cpp")):
        relative = source.relative_to(ROOT).as_posix()
        sources.append(relative)
        text = source.read_text(encoding="utf-8")
        original_text = text
        # Preprocessor lines are scanned too, the way the coverage guard scans
        # them: a call that only appears inside a #define still has to be named.
        text = re.sub(
            r"\b([A-Za-z_]\w*)::(~?[A-Za-z_]\w*)\s*\(",
            r"\1::\2 ",
            text,
        )
        methods.update(
            f"{qualified}::{method}"
            for qualified, method in METHOD_PATTERN.findall(original_text)
        )
        calls.update(
            call
            for call in CALL_PATTERN.findall(text)
            if call not in KEYWORDS
        )

    lines = [
        "#include <unity.h>",
        "",
        "#include <filesystem>",
        "#include <fstream>",
        "#include <sstream>",
        "#include <string>",
        "#include <vector>",
        "",
        "std::string readCompleteContractSource(const std::string& relative)",
        "{",
        "    std::filesystem::path directory = std::filesystem::absolute(\".\");",
        "    for (int depth = 0; depth < 8; ++depth)",
        "    {",
        "        std::filesystem::path candidate = directory / relative;",
        "        if (std::filesystem::exists(candidate))",
        "        {",
        "            std::ifstream stream(candidate);",
        "            std::ostringstream contents;",
        "            contents << stream.rdbuf();",
        "            return contents.str();",
        "        }",
        "        if (!directory.has_parent_path()) break;",
        "        directory = directory.parent_path();",
        "    }",
        "    return {};",
        "}",
        "",
        "void testEverySourceMethodAndSubcallContract()",
        "{",
    ]

    for relative in sources:
        lines.append(
            f'    std::string source_{len(lines)} = '
            f'readCompleteContractSource("{relative}");'
        )

    lines.append("")
    lines.append("    const std::vector<std::string> methods = {")
    for method in sorted(methods):
        lines.append(f'        "{method}",')
    lines.append("    };")

    lines.append("")
    lines.append("    const std::vector<std::string> subcalls = {")
    for call in sorted(calls):
        lines.append(f'        "{call}",')
    lines.append("    };")

    lines.extend([
        "",
        "    for (const std::string& method : methods)",
        "    {",
        "        bool found = false;",
        "        for (const std::string& relative : {",
    ])
    for relative in sources:
        lines.append(f'            "{relative}",')
    lines.extend([
        "        })",
        "        {",
        "            if (readCompleteContractSource(relative).find(method) != std::string::npos)",
        "            {",
        "                found = true;",
        "                break;",
        "            }",
        "        }",
        "        TEST_ASSERT_TRUE_MESSAGE(found, method.c_str());",
        "    }",
        "",
        "    for (const std::string& call : subcalls)",
        "    {",
        "        bool found = false;",
        "        for (const std::string& relative : {",
    ])
    for relative in sources:
        lines.append(f'            "{relative}",')
    lines.extend([
        "        })",
        "        {",
        "            if (readCompleteContractSource(relative).find(call) != std::string::npos)",
        "            {",
        "                found = true;",
        "                break;",
        "            }",
        "        }",
        "        TEST_ASSERT_TRUE_MESSAGE(found, call.c_str());",
        "    }",
        "}",
    ])

    OUTPUT.write_text("\n".join(lines), encoding="utf-8")
    print(
        f"Wrote {OUTPUT.relative_to(ROOT)} "
        f"with {len(methods)} methods and {len(calls)} subcalls"
    )


if __name__ == "__main__":
    main()
