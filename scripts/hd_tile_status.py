#!/usr/bin/env python3
"""Show the handoff status of registered HD tile batches."""

import argparse
from pathlib import Path


STATUSES = ("geplant", "in Arbeit", "in Prüfung", "abgenommen")
DEFAULT_BATCHES = Path(__file__).resolve().parents[1] / "docs/diorama/hd-batches"


def read_handoff(path: Path) -> tuple[str, str]:
    fields = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        if line.startswith("## "):
            break
        label, separator, value = line.partition(" – ")
        if separator:
            fields[label] = value.strip()
    status = fields.get("- **Status**", "")
    next_step = fields.get("- **Nächster Schritt**", "")
    return status, next_step


def show_status(directory: Path) -> int:
    counts = dict.fromkeys(STATUSES, 0)
    entries = []
    for path in sorted(directory.glob("*.md")):
        if path.name.lower() == "readme.md" or not path.is_file():
            continue
        status, next_step = read_handoff(path)
        if status in counts:
            counts[status] += 1
        entries.append((path.stem, status, next_step))

    print(f"{counts['abgenommen']} von {len(entries)} Kachelchargen abgenommen.")
    if not entries:
        print("Es sind noch keine Chargen angelegt.")
        return 0

    print(" · ".join(f"{counts[status]} {status}" for status in STATUSES))
    for name, status, next_step in entries:
        print(f"- {name} [{status if status in counts else 'Status fehlt oder ist ungültig'}]")
        if status != "abgenommen":
            print(f"  {next_step or 'Nächster Schritt fehlt.'}")
    return int(sum(counts.values()) != len(entries))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--batches", type=Path, default=DEFAULT_BATCHES,
                        help="Directory containing Markdown handoff files")
    args = parser.parse_args()
    try:
        result = show_status(args.batches)
    except (OSError, UnicodeError) as error:
        parser.exit(1, f"Status konnte nicht gelesen werden. {error}\n")
    raise SystemExit(result)


if __name__ == "__main__":
    main()
