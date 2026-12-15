"""Offline cross-checks for the CF2291A source migration and its ledgers."""
import csv
import re
import unittest
from pathlib import Path

from cf_versions import ROOT, NAME, indexed, inventory, source_name, render


def records(path):
    with path.open(encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))


class Versions(unittest.TestCase):
    def test_index_and_old_ids(self):
        with (ROOT / "CF2291A_versions.csv").open(encoding="utf8") as f:
            rows = list(csv.reader(f))[1:]
        self.assertEqual(rows, list(indexed()))
        markdown = (ROOT / "CF2291A_VERSIONS.md").read_text(encoding="utf8")
        self.assertEqual(markdown.split("<!-- versions -->\n")[1], render(rows))
        self.assertIn("[910.301](https://codeforces.com/contest/2291/submission/402052595)", markdown)
        for version, _, _, _, name, legacy, _ in rows:
            for label in (version, legacy, name):
                self.assertEqual(source_name(label), name)
            self.assertFalse((ROOT / legacy).exists())
        for path in (ROOT / "solvers").glob("CF2291A*"):
            if path.suffix in {".cpp", ".rs"}:
                self.assertRegex(path.name, NAME)

    def test_receipts(self):
        hashes = {row[4]: row[-1] for row in indexed()}
        for file in ["CF2291A_online.csv", "experiments/round14/checks.csv",
                     "experiments/round14/submissions.csv", "experiments/round14/tiny-cross.csv",
                     "experiments/follow14/checks.csv", "experiments/follow14/queue.csv",
                     "experiments/evo15/online.csv", "experiments/r16/online.csv", "experiments/r17/online.csv"]:
            for row in records(ROOT / file):
                name = row.get("source") or row["file"]
                self.assertEqual(hashes[name], row.get("sha256") or row["local_sha256"], name)
        for row in records(ROOT / "experiments/silicon13/online.csv"):
            self.assertEqual(hashes[source_name("21_"+row["build"])], row["sha256"])

    def test_kda_provenance(self):
        exact = set()
        for file in (ROOT / "experiments/round14/official").rglob("trials.csv"):
            for row in records(file):
                if row["source"].startswith("candidate"):
                    exact.add((row["sha"], row["lane"]))
        self.assertTrue(exact)
        rlar = {(row["sha"], "Astra" + row["lane"], "V" + row["version"])
                for rnd in ("r16", "r17") for row in records(ROOT / f"experiments/{rnd}/trials.csv")
                if row["source"].startswith("candidate")}
        for version, frame, scene, author, _, _, sha in indexed():
            if frame == "KDA" and (scene.startswith("RLAR") or (scene.startswith("Flame") and author == "AstraC")):
                self.assertIn((sha, author, version), rlar, version)
            elif frame == "KDA":
                self.assertIn((sha, author[-2:]), exact, version)

    def test_source_links_and_includes(self):
        names = set(inventory().values())
        for file in [*ROOT.rglob("*.md"), *ROOT.rglob("*.cpp"), *ROOT.rglob("*.hpp"),
                     ROOT.parent / "README.md", * (ROOT.parent / "docs").glob("*.md")]:
            if file.name in names:
                continue
            text = file.read_text(encoding="utf-8-sig")
            for target in re.findall(r'(?:\]\(|#\s*include\s*")([^"\s()]*CF2291A[^"\s()]*\.(?:cpp|rs))', text):
                self.assertIn(Path(target).name, names, (file, target))
                self.assertTrue((file.parent / target).is_file(), (file, target))


if __name__ == "__main__":
    unittest.main()
