#!/usr/bin/env python3
"""Trim a full il2cpp-functions.h to only the symbols needed by Bridgenautica."""

from __future__ import annotations

import argparse
import re
from pathlib import Path

DEFAULT_SYMBOLS = [
    "Player__get_main",
    "Player__Update",
    "Oxygen__get_Oxygen",
    "LiveMixin__get_health",
    "LiveMixin__TakeDamage",
]


def extract_declarations(source: str, symbols: list[str]) -> list[str]:
    found: list[str] = []
    for symbol in symbols:
        pattern = re.compile(
            rf"^.*\b{re.escape(symbol)}\b.*;$",
            re.MULTILINE,
        )
        match = pattern.search(source)
        if match:
            found.append(match.group(0).strip())
    return found


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path, help="Full il2cpp-functions.h from Il2CppInspector")
    parser.add_argument("output", type=Path, help="Trimmed il2cpp-functions.h output path")
    parser.add_argument(
        "--symbol",
        action="append",
        dest="symbols",
        help="Symbol to keep (repeatable). Defaults to Bridgenautica SDK set.",
    )
    args = parser.parse_args()

    symbols = args.symbols or DEFAULT_SYMBOLS
    source = args.input.read_text(encoding="utf-8", errors="replace")

    backup = args.input.with_suffix(args.input.suffix + ".bak")
    if not backup.exists():
        backup.write_text(source, encoding="utf-8")

    declarations = extract_declarations(source, symbols)
    missing = sorted(set(symbols) - {d.split()[1].split("(")[0] for d in declarations if "(" in d})

    header = [
        "#pragma once",
        "",
        '#include "il2cpp-types.h"',
        "",
        "// Auto-trimmed by tools/trim_functions.py",
        "",
    ]
    header.extend(declarations)
    header.append("")

    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text("\n".join(header), encoding="utf-8")

    print(f"Wrote {len(declarations)} declarations to {args.output}")
    if missing:
        print("Warning: symbols not found:")
        for symbol in missing:
            print(f"  - {symbol}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
