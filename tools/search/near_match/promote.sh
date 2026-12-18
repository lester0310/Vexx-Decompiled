#!/bin/bash
# usage: tools/search/near_match/promote.sh <unit> "<commit body>"
# Runs every AGENTS.md gate, flips ONLY this unit to Matching, and commits configure.py
# Set COMMIT_TRAILER to append e.g. a Co-Authored-By line.
# (just that one line, other uncommitted configure.py hunks stay in the worktree) plus src/game/<unit>.cpp.
set -e
cd "$(dirname "$0")/../../.."
u=$1; body=$2
ninja build/GJXP51/src/game/$u.o >/dev/null
r=$(python3 tools/verify_unit.py game/$u --all | tail -1); echo "$r"; [[ $r == OK* ]]
a=$(python3 tools/asmcheck.py game/$u | tail -1); echo "$a"; [[ $a == *": 0" ]]
pat="s#Object(NonMatching, \"game/$u.cpp\"#Object(Matching, \"game/$u.cpp\"#"
idx=$(mktemp)
git show HEAD:configure.py | sed "$pat" > "$idx"
cmp -s <(git show HEAD:configure.py) "$idx" && { echo "no NonMatching entry for $u"; rm -f "$idx"; exit 1; }
sed -i "$pat" configure.py
python3 configure.py >/dev/null
ninja >/dev/null 2>&1 || { ninja | tail -20; exit 1; }
sha1sum -c config/GJXP51/build.sha1
ninja build/GJXP51/report.json >/dev/null && python3 tools/generate_dashboard.py >/dev/null
h=$(git hash-object -w "$idx"); rm -f "$idx"
git update-index --cacheinfo 100755,$h,configure.py
git add src/game/$u.cpp
git commit -q -m "Match $u (${r#OK * }) and promote

$body

verify_unit $r, asmcheck 0, main.dol sha1 OK.${COMMIT_TRAILER:+

$COMMIT_TRAILER}"
git log --oneline -1
