#!/usr/bin/env python3
import argparse
import json
import sys
from pathlib import Path


def load(path: Path | None) -> dict | None:
    if path is None or not path.is_file():
        return None
    return json.loads(path.read_text())["units"]


def exact_functions(unit: dict) -> set:
    return {name for name, percent in unit.get("functions", {}).items() if percent == 100.0}


def regressions(base: dict, head: dict) -> list:
    found = []
    for name, before in sorted(base.items()):
        after = head.get(name)
        if after is None:
            if before.get("exact") or exact_functions(before):
                found.append(f"`{name}`: unit removed")
            continue
        if before.get("status") is None and after.get("status") == "compile error":
            found.append(f"`{name}`: compiled on the base, compile error now")
            continue
        if before.get("exact") and not after.get("exact"):
            found.append(f"`{name}`: unit exact on the base, not exact now")
        for function in sorted(exact_functions(before) - exact_functions(after)):
            percent = after.get("functions", {}).get(function)
            shown = "missing" if percent is None else f"{percent:.2f}%"
            found.append(f"`{name}`: `{function}` exact on the base, {shown} now")
    return found


def gains(base: dict, head: dict) -> list:
    found = []
    for name, after in sorted(head.items()):
        before = base.get(name, {})
        if after.get("exact") and not before.get("exact"):
            found.append(f"`{name}`: unit exact now")
        for function in sorted(exact_functions(after) - exact_functions(before)):
            found.append(f"`{name}`: `{function}` exact now")
    return found


def main() -> None:
    parser = argparse.ArgumentParser(description="Fail when a gameware unit or function that is exact on the base commit no longer is.")
    parser.add_argument("--build", required=True)
    parser.add_argument("--head", type=Path, required=True)
    parser.add_argument("--base", type=Path)
    args = parser.parse_args()

    head = load(args.head)
    if head is None:
        print(f"### {args.build}: no result for the head commit")
        sys.exit(1)
    base = load(args.base)
    if base is None:
        print(f"### {args.build}: no base commit to compare with; report only")
        return
    lost = regressions(base, head)
    won = gains(base, head)
    print(f"### {args.build}: {'regressions' if lost else 'no regressions'} against the base commit\n")
    for line in lost:
        print(f"- regression: {line}")
    for line in won:
        print(f"- gain: {line}")
    if not lost and not won:
        print("- no change in exact units or functions")
    if lost:
        sys.exit(1)


if __name__ == "__main__":
    main()
