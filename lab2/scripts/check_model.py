#!/usr/bin/env python3
"""Count classes, fields and behaviours declared in the per-class headers.

The script is a lightweight sanity check for the quantitative requirements of
lab 2. Declarations live in include/airline/<Module>/<Class>.h. The script
intentionally counts only declarations that end with a semicolon and skips
constructors, destructors, getters and setters.
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HEADER_DIR = ROOT / "include" / "airline"
EXCEPTIONS = ROOT / "include" / "airline" / "Exceptions.h"

MIN_CLASSES = 50
MIN_FIELDS = 150
MIN_BEHAVIOURS = 100
MIN_EXCEPTIONS = 12

class_re = re.compile(r"^class\s+(\w+)[^;]*\{\s*$")
field_re = re.compile(r"^\s+[A-Za-z_][\w:<>,\s\*&]*?\s+([a-zA-Z]\w*)_;\s*$")
method_re = re.compile(
    r"^\s+(?:virtual\s+|static\s+|explicit\s+)?[A-Za-z_][\w:<>,\s\*&]*?\s+(\w+)\s*\("
)


def scan_header(path: Path, classes: dict[str, dict[str, object]]) -> None:
    current = None
    access = "private"
    pending = ""

    for raw_line in path.read_text(encoding="utf-8").splitlines():
        line = raw_line
        if pending:
            line = pending + " " + raw_line.strip()
            pending = ""
        match = class_re.match(line)
        if match:
            current = match.group(1)
            classes[current] = {"fields": 0, "methods": []}
            access = "private"
            continue
        if current is None:
            continue
        stripped = line.strip()
        if stripped in ("public:", "private:", "protected:"):
            access = stripped[:-1]
            continue
        if access in ("private", "protected") and field_re.match(line):
            classes[current]["fields"] += 1
            continue
        if access != "public" or "(" not in line:
            continue
        if ")" not in line:
            pending = line
            continue
        if stripped.startswith(("~", "//", "*", "/*")):
            continue
        method_match = method_re.match(line)
        if not method_match:
            continue
        name = method_match.group(1)
        if name == current or name.startswith(("get", "set")):
            continue
        classes[current]["methods"].append(name)


def main() -> int:
    classes: dict[str, dict[str, object]] = {}
    headers = sorted(HEADER_DIR.glob("*/*.h"))
    for header in headers:
        scan_header(header, classes)

    exceptions = re.findall(
        r"^class\s+(\w+)\s*:\s*public\s+\w+",
        EXCEPTIONS.read_text(encoding="utf-8"),
        re.MULTILINE,
    )

    total_fields = sum(int(c["fields"]) for c in classes.values())
    total_behaviours = sum(len(c["methods"]) for c in classes.values())  # type: ignore[arg-type]

    print(f"classes:      {len(classes)} (min {MIN_CLASSES})")
    print(f"fields:       {total_fields} (min {MIN_FIELDS})")
    print(f"behaviours:   {total_behaviours} (min {MIN_BEHAVIOURS})")
    print(f"exceptions:   {len(exceptions)} (min {MIN_EXCEPTIONS})")

    ok = (
        len(classes) >= MIN_CLASSES
        and total_fields >= MIN_FIELDS
        and total_behaviours >= MIN_BEHAVIOURS
        and len(exceptions) >= MIN_EXCEPTIONS
    )
    print("result:       OK" if ok else "result:       FAILED")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
