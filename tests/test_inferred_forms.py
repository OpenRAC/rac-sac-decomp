#!/usr/bin/env python3
"""docs/inferred-forms.md lists functions of the repository, each once per table and with its size.

    python3 -m unittest discover -s tests
"""

from __future__ import annotations

import csv
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ROW = re.compile(r"^\| `([^`]+)` \| ([\d,]+) \|(.*)\|$")


EUROPE = "## The European release"


def units(config: str = "config") -> dict[str, tuple[int, str]]:
    found = {}
    for path, name in ((f"{config}/levels/units.tsv", "file"), (f"{config}/boot/units.tsv", "name")):
        with (ROOT / path).open(encoding="utf-8", newline="") as handle:
            for row in csv.DictReader((line for line in handle if not line.startswith("#")), delimiter="\t"):
                found[row[name]] = (int(row["size"]), row["source"])
    return found


class InferredFormsTest(unittest.TestCase):
    def test_every_row_is_a_published_function(self) -> None:
        usa, europe = units(), units("config/versions/pal")
        known, table, seen = usa, "", set()
        for line in (ROOT / "docs/inferred-forms.md").read_text(encoding="utf-8").splitlines():
            if line.startswith("## "):
                table = line
                known = europe if line == EUROPE else usa
            match = ROW.match(line)
            if not match:
                self.assertFalse(line.startswith("| `"), line)
                continue
            name, size, rest = match[1], int(match[2].replace(",", "")), match[3]
            self.assertNotIn((table, name), seen)
            seen.add((table, name))
            self.assertIn(name, known)
            self.assertEqual(known[name][0], size, name)
            self.assertTrue(known[name][1], f"{name} has no source")
            self.assertTrue(all(cell.strip() for cell in rest.split("|")), f"{name} has an empty cell")
        self.assertTrue(seen)


if __name__ == "__main__":
    unittest.main()
