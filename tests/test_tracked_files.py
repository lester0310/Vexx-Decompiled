"""No symbolic links and no local-only folders in Git.

On 2026-12-25 a link named tools/ref was committed from a work tree. The next fast-forward replaced the real,
ignored folder of that name with the link and its contents were lost. Git does not warn about ignored files.
"""
import subprocess
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LOCAL_ONLY = ("tools/ref", "GC source code", "orig/GJXP51/sys", "build")


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, check=True).stdout


class TrackedFilesTests(unittest.TestCase):
    def test_no_links(self):
        links = [line.split("\t", 1)[1] for line in git("ls-files", "-s").splitlines() if line.startswith("120000")]
        self.assertEqual(links, [])

    def test_local_folders_are_not_tracked(self):
        self.assertEqual(git("ls-files", "--", *LOCAL_ONLY).split("\n"), [""])

    def test_ignore_rules_also_cover_links(self):
        rules = (ROOT / ".gitignore").read_text(encoding="utf-8").splitlines()
        for name in ("tools/ref", "GC source code"):
            self.assertIn(name, rules)


if __name__ == "__main__":
    unittest.main()
