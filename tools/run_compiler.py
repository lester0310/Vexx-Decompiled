#!/usr/bin/env python3
"""Run a compiler command and start it again when it freezes.

On 2026-12-25 the assembler of ProDG froze twice under wibo: the process stayed, used no processor time
and never ended, so ninja waited for hours. The cause is not known. It is too rare to repeat on purpose.

A command counts as frozen when all its processes together use no processor time for WIBO_FREEZE_SECONDS
(default 20). A slow compile uses processor time, so it is never stopped. After a freeze the processes are stopped and the
command runs again, at most three times in total. Then the exit code is 124.

usage: tools/run_compiler.py <command> [arguments...]
"""
import os
import re
import signal
import subprocess
import sys
import time

ATTEMPTS = 3
FROZEN = 124


def seconds(text: str) -> float:
    """The TIME column of ps: [[days-]hours:]minutes:seconds."""
    days, _, rest = text.rpartition("-")
    total = 0.0
    for part in rest.split(":"):
        total = total * 60 + float(part)
    return total + 86400 * int(days or 0)


def cpu_time(group: int):
    """Processor time of all processes of the group, or None when ps gives no answer."""
    listing = subprocess.run(["ps", "-axo", "pgid=,time="], capture_output=True, text=True).stdout
    times = [seconds(m[2]) for m in re.finditer(r"^\s*(\d+)\s+(\S+)\s*$", listing, re.M) if int(m[1]) == group]
    return sum(times) if times else None


def stop(process):
    try:
        os.killpg(process.pid, signal.SIGKILL)
    except ProcessLookupError:
        pass
    process.wait()


def run(command, limit: float):
    """The exit code of the command, or None when it froze."""
    process = subprocess.Popen(command, start_new_session=True)  # a group of its own, so that all its processes can be stopped

    def interrupted(number, _frame):
        stop(process)
        sys.exit(128 + number)

    for number in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP):
        signal.signal(number, interrupted)
    last, since = None, time.monotonic()
    while True:
        try:
            code = process.wait(timeout=limit / 4)
            return code if code >= 0 else 128 - code
        except subprocess.TimeoutExpired:
            pass
        used = cpu_time(process.pid)
        if used is None or used != last:
            last, since = used, time.monotonic()
        elif time.monotonic() - since >= limit:
            stop(process)
            return None


def main() -> int:
    command = sys.argv[1:]
    if not command:
        sys.stderr.write(__doc__)
        return 2
    limit = float(os.environ.get("WIBO_FREEZE_SECONDS", "20"))
    for attempt in range(1, ATTEMPTS + 1):
        code = run(command, limit)
        if code is not None:
            return code
        sys.stderr.write("wibo: the compiler froze (no processor time for %g s), attempt %d of %d: %s\n" % (limit, attempt, ATTEMPTS, command[-1]))
    return FROZEN


if __name__ == "__main__":
    sys.exit(main())
