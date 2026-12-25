"""tools/run_compiler.py: a frozen compiler is stopped and started again."""
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import run_compiler  # noqa: E402


def run(script, limit="0.4"):
    return subprocess.run([sys.executable, str(ROOT / "tools/run_compiler.py"), "/bin/sh", "-c", script], capture_output=True, text=True,
                          env=dict(os.environ, WIBO_FREEZE_SECONDS=limit), timeout=60)


class RunCompiler(unittest.TestCase):
    def test_result_and_output_pass_through(self):
        result = run("echo out; echo err >&2; exit 3")
        self.assertEqual((result.returncode, result.stdout, result.stderr), (3, "out\n", "err\n"))

    def test_a_freeze_is_started_again(self):
        with tempfile.TemporaryDirectory() as folder:
            mark = folder + "/mark"
            # The child freezes, as the assembler does below the compiler driver.
            result = run('if [ -e "%s" ]; then echo done; else touch "%s"; sleep 50; echo late; fi' % (mark, mark))
        self.assertEqual((result.returncode, result.stdout), (0, "done\n"))
        self.assertIn("froze", result.stderr)

    def test_gives_up_after_three_freezes(self):
        result = run("sleep 50; true", "0.2")
        self.assertEqual(result.returncode, run_compiler.FROZEN)
        self.assertEqual(result.stderr.count("froze"), run_compiler.ATTEMPTS)

    def test_a_slow_command_that_works_is_left_alone(self):
        busy = "import time\nend = time.time() + 3\nwhile time.time() < end: pass"
        result = run('"%s" -c "%s"; echo done' % (sys.executable, busy), "1.2")
        self.assertEqual((result.returncode, result.stdout, result.stderr), (0, "done\n", ""))

    def test_time_column_of_ps(self):
        self.assertEqual([run_compiler.seconds(t) for t in ("0:01.50", "01:02:03", "2-00:00:01")], [1.5, 3723, 172801])


if __name__ == "__main__":
    unittest.main()
