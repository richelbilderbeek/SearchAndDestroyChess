#!/usr/bin/env python3
"""Update the proof in docs/requirements.md.

The first piece of proof of each requirement that is done
links to its test, which has the documentation '/// Tests R1.2: ...'.
Screenshots and GitHub issues are kept.
A requirement without a test is left as it is:
the tests check that only requirements that cannot be tested have none.

Usage, from the root folder of the repository:

    ./scripts/update_requirements_proof.py
"""

import re
import sys
from pathlib import Path

REQUIREMENTS_FILE = Path("docs/requirements.md")
TEST_FILES = ["searchanddestroychess_test.cpp"]
CODE_URL = "https://github.com/richelbilderbeek/SearchAndDestroyChess/blob/main"


def find_tests():
    """Get the link to the test of each requirement."""
    links = {}
    for test_file in TEST_FILES:
        lines = Path(test_file).read_text(encoding="utf-8").split("\n")
        for line_number, line in enumerate(lines, start=1):
            match = re.match(r" */// Tests (R[0-9.]*[0-9]): ", line)
            if match:
                if match[1] in links:
                    sys.exit(f"{match[1]} is tested more than once")
                links[match[1]] = f"{CODE_URL}/{test_file}#L{line_number}"
    return links


def update_row(line, tests):
    """Update the proof in a row of a table of requirements."""
    match = re.match(r"\| (R[0-9][^ ]*) \| (.*) \| Done \| ([^|]*) \|$", line)
    if not match:
        return line
    requirement_id, text, proof = match.groups()
    if requirement_id not in tests:
        print(f"{requirement_id} is done, but has no test")
        return line
    other_links = [
        link
        for link in re.findall(r"\]\(([^)]*)\)", proof)
        if link.endswith(".png") or "/issues/" in link
    ]
    links = [tests[requirement_id]] + other_links
    new_proof = ", ".join(f"[{i}]({link})" for i, link in enumerate(links, start=1))
    return f"| {requirement_id} | {text} | Done | {new_proof} |"


def main():
    """Update the file with the requirements."""
    tests = find_tests()
    lines = REQUIREMENTS_FILE.read_text(encoding="utf-8").split("\n")
    new_lines = [update_row(line, tests) for line in lines]
    REQUIREMENTS_FILE.write_text("\n".join(new_lines), encoding="utf-8")


if __name__ == "__main__":
    main()
