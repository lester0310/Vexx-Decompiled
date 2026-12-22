#!/usr/bin/env python3
"""Generate the Phase 2 dashboard from the current build report and splits.

Adds (2026-12-19):
  - Memory map heat grid (address-space visual reference)
  - Progress history snapshots + trend sparklines (analysis-notes/dashboard-history.jsonl)
  - DOL verification / stale-report banners
  - Byte-weighted vs unit-count dual progress
  - Recommended next-targets queue in the pending section
  - Drill-down links to analysis-notes/units/<name>/ note folders
  - --check mode for CI (fails on stale report or DOL mismatch)

Adds (2026-12-22):
  - Rewrites the README.md progress badges and table with the same figures
    (see tools/readme_progress.py)
"""
import argparse
import datetime
import hashlib
import html
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from readme_progress import update_readme_file  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build/GJXP51/report.json"
SPLITS = ROOT / "config/GJXP51/splits.txt"
DOL = ROOT / "build/GJXP51/main.dol"
SHA_FILE = ROOT / "config/GJXP51/build.sha1"
CONFIGURE = ROOT / "configure.py"
OUTPUT = ROOT / "analysis-notes/decomp_progress_dashboard.html"
DATA_OUTPUT = ROOT / "analysis-notes/dashboard-data.js"
CSS_OUTPUT = ROOT / "analysis-notes/dashboard.css"
HISTORY_OUTPUT = ROOT / "analysis-notes/dashboard-history.jsonl"
UNIT_NOTES = ROOT / "analysis-notes/units"

# The ranges are planning regions, not claims about recovered behavior.
SPANS = [
    (1, 0x80159BB4, 0x80207978, "Gameplay entities, bosses and world mechanics"),
    (2, 0x80044584, 0x800ABACC, "Scene graph, resources and particles"),
    (3, 0x800B9FA0, 0x800FDF70, "Actors, skeletal animation and morphs"),
    (4, 0x80015C30, 0x8004448C, "String foundation, game loop and platform HAL"),
    (5, 0x800FE04C, 0x80123678, "Collision and spatial physics"),
    (6, 0x8020860C, 0x802257A8, "Camera, HUD and water"),
    (7, 0x8022617C, 0x8023EA30, "Containers and resources"),
    (8, 0x8014358C, 0x80159658, "Audio hardware and save state"),
    (9, 0x801236B8, 0x8013890C, "Fog, debug rendering and spatial trees"),
    (10, 0x80003380, 0x8000D37C, "Platform boot, DVD, memory card and video"),
]

# Band colors must stay in sync with the status legend and the memory map.
COLOR_MATCHING = "#43856f"
COLOR_LOW = "#aeb8c7"       # < 80%
COLOR_MID = "#d49b37"       # 80-89.99%
COLOR_HIGH = "#7f9dd8"      # 90-99.99%
COLOR_FULL = "#866cbd"      # 100%, still NonMatching
COLOR_UNKNOWN = "#6f7785"   # similarity unavailable

SPAN_COLORS = ["#e85d75", "#ef9651", "#e2ad42", "#4b83df", "#9669da",
               "#dc6fa1", "#37a69a", "#39a5c2", "#7474d8", "#24a580"]

# Whole code address space covered by the planning spans (for the tooltip position bar).
SPACE_START = min(start for _, start, _, _ in SPANS)
SPACE_END = max(end for _, _, end, _ in SPANS)


def esc(value):
    return html.escape(str(value), quote=True)


def integer(measures, key):
    return int(measures.get(key, 0))


def read_splits():
    entries = []
    name = None
    for line in SPLITS.read_text(encoding="utf-8").splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            name = line[:-1]
        match = re.search(r"\.text\s+start:(0x[0-9a-fA-F]+)\s+end:(0x[0-9a-fA-F]+)", line)
        if name and match:
            entries.append((re.sub(r"\.c(pp)?$", "", name), int(match[1], 16), int(match[2], 16)))
    return entries


def read_report():
    if not REPORT.is_file():
        raise SystemExit("Missing build/GJXP51/report.json; run ninja build/GJXP51/report.json first")
    return json.loads(REPORT.read_text(encoding="utf-8"))


def read_configured_statuses():
    statuses = {}
    pattern = re.compile(r'Object\((Matching|NonMatching),\s*"game/([^"]+)"(?:\s*,[^)]*)?\)')
    for status, source in pattern.findall(CONFIGURE.read_text(encoding="utf-8")):
        statuses["game/" + source] = status
    return statuses


def source_has_placeholder(path, cache):
    if not path:
        return None
    if path not in cache:
        file = ROOT / path
        cache[path] = "Subsystem routine" in file.read_text(encoding="utf-8", errors="replace") if file.is_file() else None
    return cache[path]


def build_spans(report):
    units = {u["name"].removeprefix("main/"): u for u in report.get("units", [])}
    entries = read_splits()
    cache = {}
    result = []
    for number, start, end, title in SPANS:
        row = {"number": number, "start": start, "end": end, "title": title,
               "split_bytes": 0, "reported_bytes": 0, "matched_bytes": 0,
               "complete_bytes": 0, "units": 0, "marked_units": 0,
               "missing_sources": 0, "excluded_edge_bytes": 0}
        for name, first, last in entries:
            if first >= end or last <= start:
                continue
            overlap = min(end, last) - max(start, first)
            row["split_bytes"] += overlap
            if first < start or last > end:
                row["excluded_edge_bytes"] += overlap
                continue
            unit = units.get(name)
            if not unit:
                row["missing_sources"] += 1
                continue
            measures = unit.get("measures", {})
            meta = unit.get("metadata", {})
            row["units"] += 1
            row["reported_bytes"] += integer(measures, "total_code")
            row["matched_bytes"] += integer(measures, "matched_code")
            row["complete_bytes"] += integer(measures, "complete_code")
            marker = source_has_placeholder(meta.get("source_path"), cache)
            if marker:
                row["marked_units"] += 1
            elif marker is None:
                row["missing_sources"] += 1
        row["percent"] = 100.0 * row["matched_bytes"] / row["reported_bytes"] if row["reported_bytes"] else 0.0
        result.append(row)
    return result


PENDING_FILE = ROOT / "PENDING-UNITS.md"
BLOCKED_FILE = ROOT / "analysis-notes/evidence/blocked-registry.json"
PENDING_MARKS = {" ": "Pending", "~": "In progress", "!": "Blocked", "x": "Ready to promote"}


def read_pending_marks():
    """Status markers kept by hand in PENDING-UNITS.md ([~] [!] [x])."""
    marks = {}
    if PENDING_FILE.is_file():
        for line in PENDING_FILE.read_text(encoding="utf-8").splitlines():
            match = re.match(r"^- \[(.)\] (\S+) ", line)
            if match:
                marks[match[2]] = match[1]
    return marks


def read_blocked():
    blocked = {}
    if BLOCKED_FILE.is_file():
        for entry in json.loads(BLOCKED_FILE.read_text(encoding="utf-8")):
            if entry.get("class") and entry["class"] != "resolved":
                blocked[entry["unit"]] = {"class": entry["class"], "notes": entry.get("notes", "")}
    return blocked


def locally_edited_sources():
    """Source files with uncommitted changes (work in progress)."""
    import subprocess
    try:
        out = subprocess.run(["git", "status", "--porcelain", "--", "src/game"], cwd=ROOT,
                             capture_output=True, text=True, timeout=30).stdout
    except (OSError, subprocess.SubprocessError) as error:
        print("WARNING: git status failed; 'edited' markers may be missing: {}".format(error), file=sys.stderr)
        return set()
    return {line[3:].strip() for line in out.splitlines() if len(line) > 3}


def band_color(status, fuzzy):
    if status == "Matching":
        return COLOR_MATCHING
    if fuzzy is None:
        return COLOR_UNKNOWN
    if fuzzy < 80:
        return COLOR_LOW
    if fuzzy < 90:
        return COLOR_MID
    if fuzzy < 100:
        return COLOR_HIGH
    return COLOR_FULL


def build_pending(units, statuses):
    starts = {name: start for name, start, _ in read_splits()}
    marks = read_pending_marks()
    blocked = read_blocked()
    edited = locally_edited_sources()
    cache = {}
    rows = []
    for unit in units:
        meta, measures = unit.get("metadata", {}), unit.get("measures", {})
        source = meta.get("source_path", "")
        if statuses.get(source.removeprefix("src/"), "NonMatching") == "Matching":
            continue
        name = unit.get("name", "").removeprefix("main/game/")
        size = integer(measures, "total_code")
        matched = integer(measures, "matched_code")
        fuzzy = float(measures["fuzzy_match_percent"]) if measures.get("fuzzy_match_percent") is not None else None
        functions = [f for f in unit.get("functions", []) if int(f.get("size", 0)) > 0]
        open_functions = [f for f in functions if float(f.get("fuzzy_match_percent", 0.0)) < 100.0]
        open_functions.sort(key=lambda f: (-float(f.get("fuzzy_match_percent", 0.0)), int(f["size"])))
        nearest = None
        if open_functions:
            f = open_functions[0]
            nearest = {"name": f["name"], "fuzzy": round(float(f.get("fuzzy_match_percent", 0.0)), 2),
                       "size": int(f["size"])}
        state = PENDING_MARKS.get(marks.get(name, " "), "Pending")
        block = blocked.get(name)
        if block and state == "Pending":
            state = "Blocked"
        if not open_functions and fuzzy is not None and fuzzy >= 100.0 and state == "Pending":
            state = "Ready to promote"
        address = starts.get("game/" + name)
        span = next((n for n, lo, hi, _ in SPANS if address is not None and lo <= address < hi), None)
        rows.append({
            "name": name, "source": source, "state": state,
            "address": "0x{:08X}".format(address) if address is not None else "",
            "span": span, "size": size, "matched": matched,
            "functions": len(functions), "matched_functions": integer(measures, "matched_functions"),
            "fuzzy": round(fuzzy, 2) if fuzzy is not None else None,
            "nearest": nearest,
            "blocker": block["class"] if block else "",
            "blocker_notes": block["notes"][:400] if block else "",
            "stub": bool(source_has_placeholder(source, cache)),
            "edited": source in edited,
            "notes": (UNIT_NOTES / name).is_dir(),
        })
    return rows


def dol_status():
    if not DOL.is_file() or not SHA_FILE.is_file():
        return "Unavailable at generation time"
    expected = SHA_FILE.read_text(encoding="utf-8").split()[0].lower()
    actual = hashlib.sha1(DOL.read_bytes()).hexdigest()
    return ("OK" if actual == expected else "MISMATCH") + " at generation time (" + actual + ")"


def report_is_stale():
    """True when any source file is newer than the ObjDiff report."""
    if not REPORT.is_file():
        return True
    report_mtime = REPORT.stat().st_mtime
    newest = 0.0
    for path in (ROOT / "src" / "game").rglob("*"):
        try:
            newest = max(newest, path.stat().st_mtime)
        except OSError:
            continue
    return newest > report_mtime


def timestamp(path):
    return datetime.datetime.fromtimestamp(path.stat().st_mtime, datetime.timezone.utc).strftime("%Y-%m-%d %H:%M UTC")


# ---------------------------------------------------------------------------
# History snapshots + sparklines
# ---------------------------------------------------------------------------

def read_history():
    if not HISTORY_OUTPUT.is_file():
        return []
    entries = []
    for line in HISTORY_OUTPUT.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if line:
            try:
                entries.append(json.loads(line))
            except json.JSONDecodeError:
                print("WARNING: ignoring malformed history line in {}".format(HISTORY_OUTPUT), file=sys.stderr)
    return entries


def append_history(snapshot):
    HISTORY_OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    with HISTORY_OUTPUT.open("a", encoding="utf-8") as handle:
        handle.write(json.dumps(snapshot, ensure_ascii=False) + "\n")


def sparkline(values, width=220, height=36, color="#345f9c"):
    """Tiny inline SVG line chart. values: list of floats (percent)."""
    if len(values) < 2:
        return '<span class="muted">First snapshot — trend starts accumulating now.</span>'
    lo, hi = min(values), max(values)
    span = (hi - lo) or 1.0
    points = []
    for i, value in enumerate(values):
        x = i / (len(values) - 1) * (width - 8) + 4
        y = height - 6 - (value - lo) / span * (height - 12)
        points.append("{:.1f},{:.1f}".format(x, y))
    last_x, last_y = points[-1].split(",")
    return ('<svg class="spark" viewBox="0 0 {w} {h}" width="{w}" height="{h}" role="img" '
            'aria-label="trend, latest {last:.1f} percent">'
            '<polyline points="{pts}" fill="none" stroke="{c}" stroke-width="2" stroke-linecap="round"/>'
            '<circle cx="{lx}" cy="{ly}" r="3" fill="{c}"/></svg>').format(
        w=width, h=height, pts=" ".join(points), c=color, last=values[-1], lx=last_x, ly=last_y)


def build_trend(history):
    unit_values = [100.0 * e["matching_units"] / e["total_units"] for e in history if e.get("total_units")]
    byte_values = [100.0 * e["matched_bytes"] / e["total_bytes"] for e in history if e.get("total_bytes")]
    return ('<div class="spark-row"><div><span class="card-label">Units matched trend</span>' + sparkline(unit_values, color=COLOR_MATCHING) +
            '</div><div><span class="card-label">Bytes matched trend</span>' + sparkline(byte_values, color="#345f9c") +
            '</div><div class="spark-meta">{n} snapshots since {first}</div></div>').format(
        n=len(history), first=history[0]["time"] if history else "—")


# ---------------------------------------------------------------------------
# Memory map (whole-DOL squarified treemap)
# ---------------------------------------------------------------------------

def squarify(items, width, height):
    """Squarified treemap layout (Bruls et al.). items: [(key, value)].
    Returns [(key, x, y, w, h)] filling the width x height rectangle."""
    total = sum(value for _, value in items)
    if total <= 0:
        return []
    areas = [(key, value / total * width * height) for key, value in items]
    rects = []
    x = y = 0.0
    ww, hh = float(width), float(height)
    row = []

    def worst(row, r):
        values = [a for _, a in row]
        s = sum(values)
        return max(r * r * max(values) / (s * s), s * s / (r * r * min(values)))

    def layout():
        nonlocal x, y, ww, hh
        s = sum(a for _, a in row)
        if ww <= hh:
            rh = s / ww
            cx = x
            for key, a in row:
                rects.append((key, cx, y, a / rh, rh))
                cx += a / rh
            y += rh
            hh -= rh
        else:
            rw = s / hh
            cy = y
            for key, a in row:
                rects.append((key, x, cy, rw, a / rw))
                cy += a / rw
            x += rw
            ww -= rw
        row.clear()

    i = 0
    while i < len(areas):
        item = areas[i]
        r = min(ww, hh)
        if not row or worst(row + [item], r) <= worst(row, r):
            row.append(item)
            i += 1
        else:
            layout()
    if row:
        layout()
    return rects


def wrap_text(text, width_px, font_size):
    """Greedy word wrap approximating SVG text width (avg glyph ~0.52 em)."""
    max_chars = max(8, int(width_px / (font_size * 0.52)))
    lines, cur = [], ""
    for word in text.split():
        candidate = (cur + " " + word).strip()
        if len(candidate) <= max_chars:
            cur = candidate
        else:
            if cur:
                lines.append(cur)
            cur = word
    if cur:
        lines.append(cur)
    return lines


def build_memory_map(spans, unit_rows):
    """One big square representing the whole DOL code space, divided into
    sections sized by each span's code bytes. Each section is filled from
    the bottom by its matched percentage. Hover data is attached for the
    tooltip script."""
    sections = []
    for span in spans:
        sections.append({"key": "span{:02d}".format(span["number"]), "number": span["number"],
                         "title": span["title"], "start": span["start"], "end": span["end"],
                         "value": span["split_bytes"], "matched": span["matched_bytes"],
                         "reported": span["reported_bytes"], "units": span["units"], "color": None})
    outside = [u for u in unit_rows
               if u.get("address_int") is not None
               and not any(lo <= u["address_int"] < hi for _, lo, hi, _ in SPANS)
               and u["size"] > 0]
    other_value = sum(u["size"] for u in outside)
    if other_value:
        sections.append({"key": "other", "number": 0, "title": "Units outside the planning spans",
                         "start": None, "end": None, "value": other_value,
                         "matched": sum(u["matched"] for u in outside), "reported": other_value,
                         "units": len(outside), "color": COLOR_UNKNOWN})
    by_key = {s["key"]: s for s in sections}
    for i, section in enumerate(sections):
        if section["color"] is None:
            section["color"] = SPAN_COLORS[section["number"] - 1]

    size = 1000
    rects = dict((key, (rx, ry, rw, rh)) for key, rx, ry, rw, rh in squarify([(s["key"], s["value"]) for s in sections], size, size))
    parts = ['<svg class="memory-map" viewBox="0 0 {w} {h}" role="img" '
             'aria-label="Treemap of DOL memory divided into planning spans, filled by match progress" '
             'preserveAspectRatio="xMidYMid meet">'.format(w=size, h=size)]
    for key, rx, ry, rw, rh in [(s["key"],) + rects[s["key"]] for s in sections]:
        section = by_key[key]
        pct = 100.0 * section["matched"] / section["reported"] if section["reported"] else 0.0
        color = section["color"]
        attrs = 'data-key="{key}" data-title="{title}" data-pct="{pct:.2f}" data-matched="{matched}" data-reported="{reported}" data-units="{units}"'.format(
            key=key, title=esc(section["title"]), pct=pct, matched=section["matched"],
            reported=section["reported"], units=section["units"])
        if section["start"] is not None:
            attrs += ' data-start="{start}" data-end="{end}"'.format(start=section["start"], end=section["end"])
            attrs += ' data-space-start="{ss}" data-space-end="{se}"'.format(ss=SPACE_START, se=SPACE_END)
        parts.append('<g class="map-section" {attrs}><rect x="{x:.1f}" y="{y:.1f}" width="{w:.1f}" height="{h:.1f}" '
                     'rx="3" fill="{c}" fill-opacity="0.16" stroke="var(--surface)" stroke-width="1.5"/>'
                     '<rect x="{x:.1f}" y="{fy:.1f}" width="{w:.1f}" height="{fh:.1f}" fill="{c}" fill-opacity="0.92"/>{label}</g>'.format(
            attrs=attrs, x=rx, y=ry, w=rw, h=rh, c=color,
            fy=ry + rh * (1 - pct / 100.0), fh=rh * pct / 100.0,
            label=build_section_label(section, rx, ry, rw, rh, pct)))
    parts.append('</svg>')
    return "".join(parts)


def build_section_label(section, rx, ry, rw, rh, pct):
    cx = rx + rw / 2.0
    parts = []
    if rw > 90 and rh > 60:
        parts.append('<text x="{cx:.1f}" y="{y:.1f}" class="map-num" text-anchor="middle">{n:02d}</text>'.format(
            cx=cx, y=ry + rh / 2 - 8, n=section["number"]))
        parts.append('<text x="{cx:.1f}" y="{y:.1f}" class="map-pct-label" text-anchor="middle">{pct:.1f}%</text>'.format(
            cx=cx, y=ry + rh / 2 + 12, pct=pct))
        if rw > 150 and rh > 120:
            lines = wrap_text(section["title"], rw - 24, 15)[:3]
            if 18 * len(lines) <= rh - 70:
                y0 = ry + rh / 2 + 34
                for i, line in enumerate(lines):
                    parts.append('<text x="{cx:.1f}" y="{y:.1f}" class="map-name" text-anchor="middle">{line}</text>'.format(
                        cx=cx, y=y0 + i * 18, line=esc(line)))
    elif rw > 40 and rh > 26:
        parts.append('<text x="{cx:.1f}" y="{y:.1f}" class="map-num" text-anchor="middle">{n}</text>'.format(
            cx=cx, y=ry + rh / 2 + 4, n=section["number"] if section["number"] else "–"))
    return "".join(parts)


# ---------------------------------------------------------------------------
# Banners
# ---------------------------------------------------------------------------

def build_banners(dol_ok, stale):
    notices = []
    if not dol_ok:
        notices.append('<div class="notice notice-bad"><strong>Retail DOL mismatch.</strong> The built main.dol does not match '
                       'config/GJXP51/build.sha1. Do not trust byte-level claims until the linked binary verifies.</div>')
    if stale:
        notices.append('<div class="notice"><strong>Report may be stale.</strong> Source files in src/game are newer than '
                       'build/GJXP51/report.json. Rerun <code>ninja build/GJXP51/report.json</code> and regenerate this dashboard.</div>')
    if dol_ok and not stale:
        notices.append('<div class="notice notice-ok"><strong>All gates green at generation time.</strong> DOL SHA-1 verified and '
                       'the ObjDiff report is newer than every source file.</div>')
    return "".join(notices)


def next_targets_html(pending):
    """Suggested work queue: unblocked units closest to a match, smallest first."""
    candidates = [p for p in pending if p["state"] != "Blocked" and p["fuzzy"] is not None]
    candidates.sort(key=lambda p: (-p["fuzzy"], p["size"]))
    items = []
    for p in candidates[:8]:
        badge = ""
        if p["edited"]:
            badge += '<span class="tag">edited</span>'
        if p["state"] == "In progress":
            badge += '<span class="tag">in progress</span>'
        items.append('<li><a href="../{src}">{name}</a> — {fuzzy:.1f}% fuzzy · {kb} · {fn} function{s}{badge}</li>'.format(
            src=esc(p["source"]), name=esc(p["name"]), fuzzy=p["fuzzy"],
            kb="{:,} B".format(p["size"]), fn=p["functions"], s="" if p["functions"] == 1 else "s", badge=badge))
    if not items:
        return ""
    return ('<div class="panel targets" style="margin-top:1rem"><div class="status-title">Recommended next targets</div>'
            '<p class="section-copy">Unblocked pending units ranked by nearest-match similarity, smallest code first. '
            'Ranking aid only — each still needs the four-gate verification before promotion.</p>'
            '<ol>{items}</ol></div>').format(items="".join(items))


def pending_section(pending):
    total = len(pending)
    remaining = sum(p["size"] - p["matched"] for p in pending)
    near = sum(1 for p in pending if p["fuzzy"] is not None and p["fuzzy"] >= 90)
    blocked = sum(1 for p in pending if p["state"] == "Blocked")
    active = sum(1 for p in pending if p["state"] == "In progress" or p["edited"])
    ready = sum(1 for p in pending if p["state"] == "Ready to promote")
    stubs = sum(1 for p in pending if p["stub"])
    cards = [
        ("Pending units", "{:,}".format(total), "Configured NonMatching game units"),
        ("Unmatched code", "{:.2f} MB".format(remaining / 1048576), "{:,} reported code bytes not yet matched".format(remaining)),
        ("Within reach", "{:,}".format(near), "Fuzzy similarity of 90% or higher"),
        ("In progress", "{:,}".format(active), "Marked [~] or with uncommitted source edits"),
        ("Blocked", "{:,}".format(blocked), "Marked [!] or listed in the blocked registry"),
        ("Ready to promote", "{:,}".format(ready), "100% similarity, still NonMatching"),
    ]
    card_html = "".join('<div class="card"><span class="card-label">{}</span><strong class="metric">{}</strong>'
                        '<span class="card-note">{}</span></div>'.format(esc(a), esc(b), esc(c)) for a, b, c in cards)
    span_options = "".join('<option value="{0}">Span {0:02d}: {1}</option>'.format(n, esc(t)) for n, _, _, t in SPANS)
    return ('<section id="pending"><div class="section-heading"><h2>Pending units</h2>'
            '<span class="eyebrow">{total:,} NonMatching units · {stubs:,} placeholder stubs</span></div>'
            '<p class="section-copy">Every game unit not yet configured Matching, from the last ObjDiff report. '
            'Status comes from the markers in PENDING-UNITS.md and the blocked registry; '
            '“edited” means the source has uncommitted changes. The nearest function is the unfinished function '
            'with the highest similarity. Similarity is a ranking aid, not proof of a match.</p>'
            '<div class="cards pending-cards">{cards}</div>'
            '@@TARGETS@@'
            '<div class="panel" style="margin-top:1rem"><div class="filters">'
            '<label>Search <input id="p-search" type="search" placeholder="Unit, function or blocker"></label>'
            '<label>Status <select id="p-state"><option value="">All</option><option>Pending</option>'
            '<option>In progress</option><option>Blocked</option><option>Ready to promote</option></select></label>'
            '<label>Similarity <select id="p-band"><option value="">All</option><option value="95">95% and up</option>'
            '<option value="90">90–94.99%</option><option value="80">80–89.99%</option><option value="50">50–79.99%</option>'
            '<option value="0">Below 50%</option></select></label>'
            '<label>Span <select id="p-span"><option value="">All</option>{spans}</select></label>'
            '<label>Sort <select id="p-sort"><option value="fuzzy">Nearest match</option>'
            '<option value="nearest">Nearest function</option><option value="small">Smallest code</option>'
            '<option value="size">Largest code</option><option value="remaining">Most unmatched bytes</option>'
            '<option value="functions">Most functions</option><option value="address">Address</option></select></label>'
            '<label class="check"><input id="p-stubs" type="checkbox"> Hide placeholder stubs</label></div>'
            '<p id="p-count" role="status"></p><div class="table-wrap"><table class="pending-table"><thead><tr>'
            '<th>Unit</th><th>Status</th><th>Address</th><th class="num">Code</th><th class="num">Functions</th>'
            '<th>Similarity</th><th class="num">Unmatched</th><th>Nearest unfinished function</th><th>Blocker</th>'
            '</tr></thead><tbody id="p-rows"></tbody></table></div>'
            '<div class="pager"><button type="button" id="p-prev">Previous</button><span id="p-page" aria-live="polite"></span>'
            '<button type="button" id="p-next">Next</button></div></div></section>').format(
        total=total, stubs=stubs, cards=card_html, spans=span_options)


MAP_SCRIPT = r"""
(function(){
const tip=document.getElementById('map-tip');
const trends=window.DASHBOARD_SPAN_TRENDS||{};
function spark(vals,w,h,color){
 if(vals.length<2)return '<div class="tip-muted">Trend starts accumulating with the next regeneration.</div>';
 const lo=Math.min(...vals),hi=Math.max(...vals),span=(hi-lo)||1;
 const pts=vals.map((v,i)=>[(i/(vals.length-1))*(w-8)+4,h-6-((v-lo)/span)*(h-12)]);
 const line=pts.map(p=>p[0].toFixed(1)+','+p[1].toFixed(1)).join(' ');
 const last=pts[pts.length-1];
 return '<svg class="spark" width="'+w+'" height="'+h+'" viewBox="0 0 '+w+' '+h+'" role="img" aria-label="span progress trend, latest '+vals[vals.length-1].toFixed(1)+' percent">'
 +'<polyline points="'+line+'" fill="none" stroke="'+color+'" stroke-width="2" stroke-linecap="round"/>'
 +'<circle cx="'+last[0].toFixed(1)+'" cy="'+last[1].toFixed(1)+'" r="3" fill="'+color+'"/></svg>';
}
function posBar(start,end,ss,se){
 if(start==null||end==null||!se||se<=ss)return '';
 const left=((start-ss)/(se-ss))*100,width=((end-start)/(se-ss))*100;
 return '<div class="tip-posbar" title="Position in the full code address space"><span style="left:'+left.toFixed(1)+'%;width:'+Math.max(width,1.5).toFixed(1)+'%"></span></div>';
}
const kb=n=>n>=1048576?(n/1048576).toFixed(2)+' MB':n>=1024?(n/1024).toFixed(1)+' KB':n+' B';
document.querySelectorAll('.map-section').forEach(function(g){
 const d=g.dataset;
 g.addEventListener('mousemove',function(e){
  const num=d.key==='other'?'OTHER':('SPAN '+d.key.slice(4));
  const addr=(d.start&&d.end)?('0x'+(+d.start).toString(16).toUpperCase().padStart(8,'0')+' – 0x'+(+d.end).toString(16).toUpperCase().padStart(8,'0')):'units outside the planning spans';
  tip.innerHTML='<div class="tip-title">'+num+' · '+d.title+'</div>'
   +'<div class="tip-muted">'+addr+'</div>'
   +posBar(d.start,d.end,d.spaceStart,d.spaceEnd)
   +'<div class="tip-row"><span>Matched</span><b>'+kb(+d.matched)+' / '+kb(+d.reported)+' ('+(+d.pct).toFixed(1)+'%)</b></div>'
   +'<div class="tip-row"><span>Units</span><b>'+d.units+'</b></div>'
   +'<div class="tip-graph">'+spark(trends[d.key]||[],200,40,'#345f9c')+'</div>';
  tip.hidden=false;
  const pad=14,x=e.clientX+pad,y=e.clientY+pad;
  const r=tip.getBoundingClientRect();
  tip.style.left=(x+r.width>window.innerWidth?e.clientX-r.width-pad:x)+'px';
  tip.style.top=(y+r.height>window.innerHeight?e.clientY-r.height-pad:y)+'px';
 });
 g.addEventListener('mouseleave',function(){tip.hidden=true});
});
})();
"""

PENDING_SCRIPT = r"""
(function(){
const data=window.DASHBOARD_PENDING||[];const $=id=>document.getElementById(id);
const body=$('p-rows'),search=$('p-search'),state=$('p-state'),band=$('p-band'),span=$('p-span'),sort=$('p-sort'),stubs=$('p-stubs'),count=$('p-count'),prev=$('p-prev'),next=$('p-next'),label=$('p-page');
const kb=n=>n>=1048576?(n/1048576).toFixed(2)+' MB':n>=1024?(n/1024).toFixed(1)+' KB':n+' B';
function cell(tr,content,cls){const td=document.createElement('td');if(cls)td.className=cls;if(content instanceof Node)td.appendChild(content);else td.textContent=content;tr.appendChild(td);return td}
function el(tag,cls,text){const e=document.createElement(tag);if(cls)e.className=cls;if(text!=null)e.textContent=text;return e}
const rows=data.map(u=>{const tr=document.createElement('tr');
 const name=el('span');if(u.source){const a=el('a',null,u.name);a.href='../'+u.source;name.appendChild(a)}else name.textContent=u.name;
 if(u.edited)name.appendChild(el('span','tag','edited'));if(u.stub)name.appendChild(el('span','tag','stub'));
 if(u.notes){const n=el('a','tag','notes');n.href='units/'+u.name+'/';n.title='Analysis notes for this unit';name.appendChild(n)}
 cell(tr,name);
 cell(tr,el('span','state state-'+u.state.toLowerCase().replace(/ /g,'-'),u.state));
 cell(tr,u.address?el('code',null,u.address):'—').title=u.span?'Memory span '+u.span:'';
 cell(tr,kb(u.size),'num').title=u.size.toLocaleString()+' bytes';
 cell(tr,u.matched_functions+' / '+u.functions,'num');
 const sim=el('div','sim');sim.appendChild(el('b',null,u.fuzzy==null?'—':u.fuzzy.toFixed(1)+'%'));const bar=el('div','bar');const fill=el('span');fill.style.width=(u.fuzzy||0)+'%';bar.appendChild(fill);sim.appendChild(bar);cell(tr,sim);
 cell(tr,kb(Math.max(0,u.size-u.matched)),'num');
 if(u.nearest){const fn=el('span','fn');fn.appendChild(el('code',null,u.nearest.name));fn.appendChild(el('small',null,' '+u.nearest.fuzzy.toFixed(1)+'% · '+kb(u.nearest.size)));cell(tr,fn)}else cell(tr,'—');
 const b=cell(tr,u.blocker||'—');if(u.blocker_notes)b.title=u.blocker_notes;
 tr._u=u;tr._search=(u.name+' '+u.source+' '+(u.nearest?u.nearest.name:'')+' '+u.blocker).toLowerCase();return tr});
const inBand=(f,v)=>{if(v==='')return true;if(f==null)return false;const lo=Number(v),hi={95:101,90:95,80:90,50:80,0:50}[v];return f>=lo&&f<hi};
const sorters={fuzzy:(a,b)=>(b.fuzzy??-1)-(a.fuzzy??-1)||a.size-b.size,nearest:(a,b)=>((b.nearest?b.nearest.fuzzy:-1)-(a.nearest?a.nearest.fuzzy:-1))||a.size-b.size,
 small:(a,b)=>a.size-b.size,size:(a,b)=>b.size-a.size,remaining:(a,b)=>(b.size-b.matched)-(a.size-a.matched),functions:(a,b)=>b.functions-a.functions||b.size-a.size,address:(a,b)=>a.address.localeCompare(b.address)};
let page=0;const pageSize=25;
function update(){const q=search.value.toLowerCase();const f=rows.filter(r=>{const u=r._u;return r._search.includes(q)&&(!state.value||u.state===state.value)&&inBand(u.fuzzy,band.value)&&(!span.value||String(u.span)===span.value)&&!(stubs.checked&&u.stub)});
 f.sort((a,b)=>sorters[sort.value](a._u,b._u));const pages=Math.max(1,Math.ceil(f.length/pageSize));page=Math.min(page,pages-1);
 body.replaceChildren(...f.slice(page*pageSize,(page+1)*pageSize));const bytes=f.reduce((s,r)=>s+Math.max(0,r._u.size-r._u.matched),0);
 count.textContent=f.length.toLocaleString()+' of '+rows.length.toLocaleString()+' pending units · '+kb(bytes)+' unmatched';label.textContent='Page '+(page+1)+' of '+pages;prev.disabled=page===0;next.disabled=page>=pages-1}
const reset=()=>{page=0;update()};[search].forEach(e=>e.addEventListener('input',reset));[state,band,span,sort,stubs].forEach(e=>e.addEventListener('change',reset));
prev.addEventListener('click',()=>{page--;update()});next.addEventListener('click',()=>{page++;update()});update();
})();
"""

MAIN_SCRIPT = r"""
const body=document.getElementById('units'), search=document.getElementById('search'), status=document.getElementById('status'), sort=document.getElementById('sort'), count=document.getElementById('count');
const rows=(window.DASHBOARD_UNITS||[]).map(u=>{const tr=document.createElement('tr');tr.dataset.search=(u.name+' '+u.source).toLowerCase();tr.dataset.status=u.status;tr.dataset.size=u.size;tr.dataset.matched=u.matched;[u.name,u.status,u.size.toLocaleString(),u.matched.toLocaleString(),u.matched_functions+' / '+u.functions,u.fuzzy == null ? 'Unavailable' : u.fuzzy.toFixed(2)+'%'].forEach(v=>{const td=document.createElement('td');td.textContent=v;tr.appendChild(td)});const td=document.createElement('td');if(u.source){const a=document.createElement('a');a.href='../'+u.source;a.textContent=u.source;td.appendChild(a);if(u.notes){const n=document.createElement('a');n.href='units/'+u.name+'/';n.textContent=' notes';n.className='tag';td.appendChild(n)}}else td.textContent='—';tr.appendChild(td);return tr});rows.forEach(r=>body.appendChild(r));
let page=0;const pageSize=25,previous=document.getElementById('previous-page'),next=document.getElementById('next-page'),pageLabel=document.getElementById('page-label');
function update(){const q=search.value.toLowerCase(), mode=status.value;const filtered=rows.filter(r=>r.dataset.search.includes(q)&&(!mode||r.dataset.status===mode));const key=sort.value;filtered.sort((a,b)=>key==='size'?Number(b.dataset.size)-Number(a.dataset.size):key==='remaining'?(Number(b.dataset.size)-Number(b.dataset.matched))-(Number(a.dataset.size)-Number(a.dataset.matched)):a.cells[0].textContent.localeCompare(b.cells[0].textContent));const pages=Math.max(1,Math.ceil(filtered.length/pageSize));page=Math.min(page,pages-1);body.replaceChildren(...filtered.slice(page*pageSize,(page+1)*pageSize));count.textContent=filtered.length+' of '+rows.length+' units match';pageLabel.textContent='Page '+(page+1)+' of '+pages;previous.disabled=page===0;next.disabled=page>=pages-1;}
function resetPage(){page=0;update()}search.addEventListener('input',resetPage);status.addEventListener('change',resetPage);sort.addEventListener('change',resetPage);previous.addEventListener('click',()=>{page--;update()});next.addEventListener('click',()=>{page++;update()});update();
const tabs=Array.from(document.querySelectorAll('[role="tab"]'));
function selectTab(id){const chosen=tabs.find(t=>t.getAttribute('aria-controls')===id)||tabs[0];tabs.forEach(t=>{const selected=t===chosen;t.setAttribute('aria-selected',String(selected));t.tabIndex=selected?0:-1;const panel=document.getElementById(t.getAttribute('aria-controls'));panel.hidden=!selected;panel.setAttribute('role','tabpanel');panel.setAttribute('aria-labelledby',t.id);});}
tabs.forEach((tab,index)=>{tab.addEventListener('click',event=>{event.preventDefault();const id=tab.getAttribute('aria-controls');if(location.hash!=='#'+id)history.pushState(null,'','#'+id);selectTab(id)});tab.addEventListener('keydown',event=>{let target;if(event.key==='ArrowRight')target=(index+1)%tabs.length;else if(event.key==='ArrowLeft')target=(index+tabs.length-1)%tabs.length;else if(event.key==='Home')target=0;else if(event.key==='End')target=tabs.length-1;else return;event.preventDefault();tabs[target].focus();tabs[target].click();});});window.addEventListener('popstate',()=>selectTab(location.hash.slice(1)));window.addEventListener('hashchange',()=>selectTab(location.hash.slice(1)));selectTab(location.hash.slice(1)||'overview');
const themeButton=document.getElementById('theme-toggle');
function setTheme(theme){document.documentElement.dataset.theme=theme;themeButton.textContent=theme==='dark'?'Light theme':'Dark theme';try{localStorage.setItem('vexx-dashboard-theme',theme)}catch(e){}}
let savedTheme=null;try{savedTheme=localStorage.getItem('vexx-dashboard-theme')}catch(e){}setTheme(savedTheme||((window.matchMedia&&window.matchMedia('(prefers-color-scheme: dark)').matches)?'dark':'light'));
themeButton.addEventListener('click',()=>setTheme(document.documentElement.dataset.theme==='dark'?'light':'dark'));
"""

TEMPLATE = """<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Vexx decompilation status</title><link rel="stylesheet" href="dashboard.css"></head><body><div class="shell"><header class="topbar"><div class="brand"><div class="brand-mark" aria-hidden="true">V</div><div><h1>Vexx decompilation</h1><p class="subtitle"><span class="eyebrow">Retail build · GJXP51</span> <span class="eyebrow">Generated @@GENERATED@@ · report @@REPORT_TIME@@</span></p></div></div><button class="theme-toggle" id="theme-toggle" type="button" aria-label="Toggle color theme">Dark theme</button></header>
<nav class="nav" role="tablist" aria-label="Dashboard sections"><a id="tab-overview" role="tab" aria-controls="overview" aria-selected="true" href="#overview">Overview</a><a id="tab-map" role="tab" aria-controls="map" aria-selected="false" tabindex="-1" href="#map">Progress map</a><a id="tab-spans" role="tab" aria-controls="spans" aria-selected="false" tabindex="-1" href="#spans">Memory spans</a><a id="tab-source-units" role="tab" aria-controls="source-units" aria-selected="false" tabindex="-1" href="#source-units">Game units</a><a id="tab-pending" role="tab" aria-controls="pending" aria-selected="false" tabindex="-1" href="#pending">Pending units</a><a id="tab-evidence" role="tab" aria-controls="evidence" aria-selected="false" tabindex="-1" href="#evidence">Evidence</a></nav>
<main>@@BANNERS@@
<section id="overview">
<div class="cards"><div class="card"><span class="card-label">Game code exact-match measure</span><strong class="metric">@@GAME_PCT@@%</strong><span class="card-note">@@GAME_MATCHED@@ / @@GAME_TOTAL@@ ObjDiff reported bytes</span></div>
<div class="card"><span class="card-label">Game functions matched</span><strong class="metric">@@FN_MATCHED@@ / @@FN_TOTAL@@</strong><span class="card-note">@@FN_COMPLETE@@ in Matching units · @@FN_PARTIAL@@ in NonMatching units</span></div>
<div class="card"><span class="card-label">Configured Matching units</span><strong class="metric">@@UNITS_MATCHED@@ / @@UNIT_COUNT@@</strong><span class="card-note">Configuration status from configure.py</span></div>
<div class="card"><span class="card-label">NonMatching with report matches</span><strong class="metric">@@PARTIAL@@</strong><span class="card-note">Potential function-level review candidates; units remain NonMatching</span></div>
<div class="card"><span class="card-label">NonMatching with zero report matches</span><strong class="metric">@@UNSTARTED@@</strong><span class="card-note">Prioritize by subsystem and tractability</span></div>
<div class="card"><span class="card-label">Retail DOL verification</span><strong class="metric">@@DOL_SHORT@@</strong><span class="card-note">@@DOL_DETAIL@@</span></div></div>

<div class="status-overview"><div class="status-title">Configured units by status and ObjDiff similarity</div><div class="status-track" role="img" aria-label="@@STATUS_DESCRIPTION@@">@@STATUS_SEGMENTS@@</div><div class="status-legend">@@STATUS_LEGEND@@</div>
<div class="status-title dual-title">Unit progress vs byte-weighted progress</div>
<div class="dual-row"><div><span class="dual-label">Units matching <b>@@UNITS_PCT@@%</b></span><div class="status-track"><span style="background:@@COLOR_MATCHING@@;width:@@UNITS_PCT@@%"></span></div></div>
<div><span class="dual-label">Code bytes matched <b>@@GAME_PCT@@%</b></span><div class="status-track"><span style="background:#345f9c;width:@@GAME_PCT@@%"></span></div></div></div>
<div class="status-title dual-title">Progress trend</div>
@@TREND@@
<p class="section-copy">The two measures diverge because most matched units are small helpers, while the largest units (gameplay entities, scene graph) are still unrecovered. Similarity bands apply to NonMatching units and use the last ObjDiff report. Similarity is not an exact-byte match or proof of recovered behavior. Unit counts change when files are split; regenerate the report to include recent work.</p></div>

</section>
<section id="map"><div class="section-heading"><h2>Progress map</h2><span class="eyebrow">@@UNIT_COUNT@@ configured units · 10 planning spans</span></div>
<p class="section-copy">One square representing the whole GameCube DOL code space. Each section's area is proportional to its span's code size, and its solid fill rises from the bottom by the share of bytes matched so far — hover any section for its name, address range, position in the memory space, and a progress line graph. The gray "OTHER" section holds units outside the ten planning spans. Areas reflect topology; fill is an ObjDiff measure, not a byte-match proof.</p>
<div class="panel"><div class="map-scroll">@@MAP_SVG@@</div></div></section>
<section id="spans"><div class="section-heading"><h2>Memory spans</h2><span class="eyebrow">10 address regions</span></div><p class="section-copy">Ranges are start-inclusive and end-exclusive. Split bytes describe address topology. ObjDiff reported bytes use whole units inside each span; crossing units are excluded from the reported-byte measure. A unit with a placeholder marker may also contain recovered functions; absence of the marker does not prove recovery.</p>
<div class="span-grid">@@SPAN_ROWS@@</div></section>
<section id="source-units"><div class="section-heading"><h2>Game source units</h2><span class="eyebrow">@@UNIT_COUNT@@ configured units</span></div><p class="section-copy">Matching is the configured unit status. ObjDiff matched bytes and fuzzy similarity are report measures, not independent linked-byte proof.</p><div class="panel"><div class="filters">
<label>Search <input id="search" type="search" placeholder="Name or source path"></label>
<label>Status <select id="status"><option value="">All</option><option>Matching</option><option>NonMatching</option></select></label>
<label>Sort <select id="sort"><option value="name">Name</option><option value="remaining">Most unmatched reported bytes</option><option value="size">Largest code size</option></select></label></div>
<p id="count" role="status"></p><div class="table-wrap"><table><thead><tr><th>Unit</th><th>Configuration</th><th>Code bytes</th><th>ObjDiff matched bytes</th><th>Matched functions</th><th>Fuzzy similarity</th><th>Source</th></tr></thead><tbody id="units"></tbody></table></div><div class="pager"><button type="button" id="previous-page">Previous</button><span id="page-label" aria-live="polite"></span><button type="button" id="next-page">Next</button></div></div></section>
@@PENDING_SECTION@@
<section id="evidence"><div class="section-heading"><h2>Evidence and verification</h2><span class="eyebrow">Research notes</span></div>
<div class="phase-roadmap" aria-label="Project phases">
<article class="phase-card done"><div class="phase-step"><span class="phase-index">Phase 1</span><span class="phase-state">Established</span></div><h3>Foundation &amp; coverage</h3><p>Target build, split map, and retail fallback are in place for GJXP51.</p></article>
<article class="phase-card current" aria-current="step"><div class="phase-step"><span class="phase-index">Phase 2</span><span class="phase-state">Current phase</span></div><h3>Recover source code</h3><p>Reconstruct readable C++98 per unit and match retail instructions under the no-new-assembly rule.</p></article>
<article class="phase-card"><div class="phase-step"><span class="phase-index">Phase 3</span><span class="phase-state">Next focus</span></div><h3>Verify &amp; promote</h3><p>Apply exact-match, clean-source, linked-DOL, and regression gates before promoting units.</p></article>
<article class="phase-card"><div class="phase-step"><span class="phase-index">Phase 4</span><span class="phase-state">End goal</span></div><h3>Complete the decompilation</h3><p>Replace remaining fallback behavior and reach full byte-for-byte project coverage.</p></article>
</div>
<ul class="evidence-list"><li><a href="sessions/2026-11-03-phase2-cleanup-audit.md">Phase 2 cleanup audit</a></li>
<li><a href="sessions/gc-dvd-gamecube-open-match-investigation.md">GAMECUBE_Open linked-byte investigation</a></li>
<li><a href="sessions/gc-dvd-init-async-load-exact-match-report.md">InitAsyncLoad linked-byte evidence</a></li>
<li><a href="units/">Per-unit analysis notes index</a></li></ul>
<p class="section-copy">Native tests and inline-assembly checks are not run by this dashboard. See the audit and rerun the relevant checks before making a current claim.</p></section></main></div>
<script src="dashboard-data.js"></script>
<script>@@MAIN_SCRIPT@@</script>
<div id="map-tip" class="map-tip" hidden></div>
<script>@@MAP_SCRIPT@@</script>
<script>@@PENDING_SCRIPT@@</script></body></html>"""

CSS = """:root{color-scheme:light;--bg:#f4f6fb;--surface:#fff;--text:#191c22;--muted:#555f70;--border:#dfe3eb;--accent:#345f9c;--accent-soft:#e7efff;--shadow:0 1px 3px #172b4d0b,0 5px 18px #172b4d0a;--bar:#e5e9f0;--warning:#fff7e5;--warning-border:#e7bd5e}
:root[data-theme="dark"]{color-scheme:dark;--bg:#111318;--surface:#1b1e24;--text:#e3e2e9;--muted:#c1c6d1;--border:#343943;--accent:#a9c7ff;--accent-soft:#28364d;--shadow:0 2px 10px #0003;--bar:#353943;--warning:#342b1b;--warning-border:#ad8340}
*{box-sizing:border-box}html{scroll-behavior:smooth}body{margin:0;background:var(--bg);color:var(--text);line-height:1.55;font-family:Roboto,'Segoe UI',system-ui,sans-serif}a{color:var(--accent)}a:hover{text-decoration-thickness:2px}button,input,select{font:inherit;border:1px solid var(--border);border-radius:.65rem;background:var(--surface);color:var(--text);min-height:44px;padding:.55rem .9rem}button{cursor:pointer}:focus-visible{outline:3px solid var(--accent);outline-offset:3px}
.shell{max-width:1360px;margin:auto;padding:0 clamp(1rem,4vw,3.5rem) 4rem}.topbar{padding:1.8rem 0 1.1rem;display:flex;justify-content:space-between;gap:1rem;align-items:center}.brand{display:flex;gap:1rem;align-items:center}.brand-mark{width:46px;height:46px;display:grid;place-items:center;border-radius:14px;background:linear-gradient(145deg,#4779bd,#294c80);color:var(--surface);font-weight:850;font-size:1.35rem;box-shadow:0 5px 14px #345f9c35}h1{font-size:1.8rem;line-height:1.2;margin:0;letter-spacing:-.04em;font-weight:650}.subtitle{margin:.55rem 0 0;color:var(--muted);font-size:.92rem}.theme-toggle{padding:.55rem 1rem;white-space:nowrap}
.nav{position:sticky;top:0;z-index:5;display:flex;gap:.45rem;overflow-x:auto;background:color-mix(in srgb,var(--bg) 92%,transparent);backdrop-filter:blur(12px);border:0;border-bottom:1px solid var(--border);padding:.65rem 0}.nav a{white-space:nowrap;padding:.55rem 1rem;border-radius:999px;text-decoration:none;color:var(--muted);font-size:.88rem;font-weight:650}.nav a[aria-selected="true"]{background:var(--accent);color:var(--bg)}[hidden]{display:none!important}
section{margin:2.4rem 0;scroll-margin-top:1rem}.section-heading{display:flex;align-items:baseline;justify-content:space-between;gap:1rem;flex-wrap:wrap;margin-bottom:.35rem}h2{font-size:1.35rem;font-weight:650;letter-spacing:-.025em;margin:0}.section-copy{max-width:82rem;color:var(--muted);font-size:.87rem;margin:.45rem 0 1.2rem}.eyebrow{font-size:.72rem;letter-spacing:.04em;text-transform:uppercase;color:var(--accent);background:var(--accent-soft);padding:.35rem .7rem;border-radius:99px;font-weight:750}
.notice{border:0;border-left:4px solid #d59e36;background:var(--warning);border-radius:.4rem 1rem 1rem .4rem;padding:1rem 1.2rem;font-size:.9rem;margin:1.5rem 0}.notice strong{color:var(--text)}.notice-ok{border-left-color:#43856f;background:#e9f5f0}:root[data-theme="dark"] .notice-ok{background:#1c2b25}.notice-bad{border-left-color:#c0392b;background:#fdecea}:root[data-theme="dark"] .notice-bad{background:#3a2222}
.cards{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:.9rem}.card,.span-card,.panel{background:var(--surface);border:1px solid var(--border);border-radius:1rem;box-shadow:var(--shadow)}.card{position:relative;padding:1.15rem 1.25rem;min-width:0;transition:transform .16s,box-shadow .16s}.card:hover{transform:translateY(-2px);box-shadow:0 7px 22px #172b4d16}.card:first-child{border-top:3px solid var(--accent)}.card:nth-child(2){border-top:3px solid #478a75}.card:nth-child(3){border-top:3px solid #7184a4}.card-label{font-size:.72rem;letter-spacing:.045em;text-transform:uppercase;color:var(--muted);font-weight:750}strong.metric{display:block;font-size:1.55rem;line-height:1.35;letter-spacing:-.04em;margin:.55rem 0;font-variant-numeric:tabular-nums;overflow-wrap:anywhere}.card-note{color:var(--muted);font-size:.76rem}
.status-overview{margin-top:1rem;padding:1.1rem 1.25rem;background:var(--surface);border:1px solid var(--border);border-radius:1rem;box-shadow:var(--shadow)}.status-title{font-size:.82rem;font-weight:700;margin-bottom:.65rem}.dual-title{margin-top:1.1rem}.dual-row{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:1rem}.dual-label{font-size:.78rem;color:var(--muted)}.dual-label b{color:var(--text);font-variant-numeric:tabular-nums}.status-track{display:flex;height:12px;overflow:hidden;border-radius:99px;background:var(--bar);margin:.3rem 0}.status-track span{display:block;height:100%}.status-legend{display:flex;flex-wrap:wrap;gap:.55rem 1.3rem;margin-top:.7rem;color:var(--muted);font-size:.78rem}.status-legend b{color:var(--text)}.dot{display:inline-block;width:8px;height:8px;border-radius:50%;margin-right:.4rem}
.span-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:1rem}.span-card{padding:1.25rem;border-top:0;border-left:3px solid var(--span-color)}.span-heading{display:flex;justify-content:space-between;align-items:center;gap:1rem}.span-tag{font-size:.7rem;letter-spacing:.08em;font-weight:800;color:var(--span-color);padding:.25rem .55rem;border-radius:99px;background:color-mix(in srgb,var(--span-color) 13%,var(--surface))}.span-score{font-weight:800;font-size:1.1rem}.span-score small{font-size:.7rem;color:var(--muted);font-weight:600}.span-card h3{margin:.65rem 0 .2rem;font-size:1rem;line-height:1.35}code{font-family:ui-monospace,SFMono-Regular,Consolas,monospace;font-size:.78rem;overflow-wrap:anywhere}.span-card code{color:var(--muted)}.bar{height:.55rem;background:var(--bar);border-radius:1rem;margin:1rem 0;overflow:hidden}.bar span{display:block;height:100%;background:var(--span-color);border-radius:inherit}.span-metrics{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:.75rem 1rem}.span-metrics div{display:flex;flex-direction:column;gap:.15rem;min-width:0}.span-metrics span{font-size:.72rem;color:var(--muted)}.span-metrics strong{font-size:.83rem;font-variant-numeric:tabular-nums}
.panel{padding:1.2rem 1.3rem}.filters{display:flex;gap:1rem;flex-wrap:wrap;align-items:end;padding-bottom:.6rem}.filters label{display:flex;flex-direction:column;gap:.4rem;font-size:.75rem;color:var(--muted);font-weight:700}input[type=search]{min-width:min(25rem,45vw)}#count{font-size:.8rem;color:var(--muted)}.table-wrap{overflow-x:auto}table{border-collapse:collapse;width:100%;font-size:.84rem}th,td{padding:.82rem .7rem;border-bottom:1px solid var(--border);text-align:left;vertical-align:top}th{color:var(--muted);font-size:.7rem;text-transform:uppercase;letter-spacing:.05em;white-space:nowrap}thead{position:sticky;top:54px;z-index:2;background:var(--surface)}th{padding-block:.9rem;border-bottom:2px solid var(--border)}tbody tr:nth-child(even){background:color-mix(in srgb,var(--surface) 92%,var(--bg))}tbody tr:hover{background:var(--accent-soft)}td:nth-child(1){font-weight:650}td:nth-child(2){white-space:nowrap}
.memory-map{width:100%;height:auto;display:block;max-width:820px;margin:auto}.map-scroll{overflow-x:auto}.map-num{font-size:26px;font-weight:800;fill:var(--text);pointer-events:none}.map-pct-label{font-size:20px;font-weight:700;fill:var(--text);opacity:.75;pointer-events:none}.map-name{font-size:15px;font-weight:600;fill:var(--text);opacity:.8;pointer-events:none}.map-section{cursor:pointer}.map-section:hover rect{stroke:var(--accent);stroke-width:2}
.map-tip{position:fixed;z-index:60;max-width:320px;background:var(--surface);border:1px solid var(--border);border-radius:.8rem;box-shadow:0 8px 28px #172b4d2e;padding:.85rem 1rem;font-size:.82rem;pointer-events:none}.tip-title{font-weight:750;margin-bottom:.15rem}.tip-muted{color:var(--muted);font-size:.76rem;margin-bottom:.4rem;overflow-wrap:anywhere}.tip-row{display:flex;justify-content:space-between;gap:1rem;margin:.2rem 0}.tip-row span{color:var(--muted)}.tip-row b{font-variant-numeric:tabular-nums}.tip-graph{margin-top:.5rem}.tip-posbar{position:relative;height:8px;border-radius:99px;background:var(--bar);margin:.45rem 0 .2rem}.tip-posbar span{position:absolute;top:0;bottom:0;border-radius:99px;background:var(--accent)}
.spark-row{display:flex;gap:2rem;flex-wrap:wrap;align-items:center}.spark-row svg.spark{display:block;margin-top:.3rem}.spark-meta{font-size:.78rem;color:var(--muted)}
.targets ol{margin:.5rem 0 0;padding-left:1.25rem}.targets li{margin:.35rem 0;font-size:.87rem}
.evidence-list{display:flex;gap:.75rem;flex-wrap:wrap;padding:0;list-style:none}.evidence-list a{display:block;padding:.65rem 1rem;background:var(--accent-soft);border-radius:99px;text-decoration:none;font-size:.86rem;font-weight:600;color:var(--accent)}.muted{color:var(--muted)}
.pager{display:flex;align-items:center;gap:.8rem;margin-top:1rem;flex-wrap:wrap}.pager button{padding:.4rem 1rem}.pager button:disabled{opacity:.45;cursor:default}
.pending-cards{margin-top:1rem}.filters .check{flex-direction:row;align-items:center;gap:.5rem;min-height:44px}.filters .check input{min-height:auto;width:1.1rem;height:1.1rem}
.pending-table thead{position:static}.pending-table td,.pending-table th{white-space:nowrap}.pending-table td:nth-child(n+8){white-space:normal;min-width:10rem}.pending-table td:first-child{white-space:normal;overflow-wrap:anywhere;min-width:12rem}.pending-table td:nth-child(8) code{display:block}.pending-table .num{text-align:right;font-variant-numeric:tabular-nums}.pending-table td.wrap{white-space:normal;min-width:14rem}
.state{display:inline-block;padding:.15rem .55rem;border-radius:99px;font-size:.72rem;font-weight:700}.state-pending{background:var(--bar);color:var(--muted)}.state-in-progress{background:#e6effd;color:#2f5f9e}.state-blocked{background:#fbe6e6;color:#a23b3b}.state-ready-to-promote{background:#e2f3ea;color:#25734f}:root[data-theme="dark"] .state-in-progress{background:#26374f;color:#a9c7ff}:root[data-theme="dark"] .state-blocked{background:#4a2627;color:#f2b3b3}:root[data-theme="dark"] .state-ready-to-promote{background:#1f3d30;color:#9fdcbc}
.tag{display:inline-block;margin-left:.35rem;padding:.05rem .4rem;border-radius:.35rem;font-size:.66rem;font-weight:700;background:var(--accent-soft);color:var(--accent);text-decoration:none}
.sim{display:flex;align-items:center;gap:.5rem}.sim .bar{width:3.5rem;margin:0;height:.4rem;--span-color:var(--accent)}.sim b{font-variant-numeric:tabular-nums;font-weight:650;min-width:3.6rem}.fn small{color:var(--muted)}
.phase-roadmap{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:.8rem;margin:1.35rem 0 1.6rem}.phase-card{position:relative;padding:1rem 1rem 1rem 1.15rem;background:var(--surface);border:1px solid var(--border);border-radius:.9rem;box-shadow:var(--shadow)}.phase-card:before{content:"";position:absolute;left:0;top:.8rem;bottom:.8rem;width:3px;background:var(--border);border-radius:0 4px 4px 0}.phase-card.done:before{background:#43856f}.phase-card.current{background:var(--accent-soft);border:2px solid var(--accent);padding:.94rem 1.05rem}.phase-card.current:before{background:var(--accent)}.phase-step{display:flex;justify-content:space-between;gap:.5rem;margin-bottom:.45rem}.phase-index{font-size:.68rem;font-weight:800;letter-spacing:.08em;color:var(--muted);text-transform:uppercase}.phase-state{font-size:.65rem;font-weight:750;border-radius:99px;padding:.2rem .5rem;background:var(--bg);color:var(--muted);white-space:nowrap}.phase-card.done .phase-state{color:#26745e;background:#e4f3ec}.phase-card.current .phase-state{color:var(--accent);background:var(--surface)}.phase-card h3{font-size:.92rem;margin:.1rem 0 .35rem;line-height:1.3}.phase-card p{font-size:.76rem;color:var(--muted);line-height:1.45;margin:0}
@media(max-width:900px){.cards{grid-template-columns:repeat(2,minmax(0,1fr))}.phase-roadmap{grid-template-columns:repeat(2,minmax(0,1fr))}}@media(max-width:600px){.cards,.span-grid,.dual-row{grid-template-columns:1fr}.topbar{align-items:flex-start}h1{font-size:1.45rem}.nav a{padding:.5rem .75rem}.filters{display:grid;grid-template-columns:1fr}input[type=search]{min-width:0}.status-legend{display:grid;grid-template-columns:1fr 1fr}.phase-roadmap{grid-template-columns:1fr;gap:.6rem}}
@media(prefers-reduced-motion:reduce){html{scroll-behavior:auto}}
"""


def run_check():
    """CI-friendly verification: exit nonzero when the dashboard inputs are unhealthy."""
    problems = []
    dol = dol_status()
    if not dol.startswith("OK"):
        problems.append("DOL verification: " + dol)
    if report_is_stale():
        problems.append("report.json is older than src/game sources; rerun ninja build/GJXP51/report.json")
    if not REPORT.is_file():
        problems.append("missing build/GJXP51/report.json")
    if problems:
        for problem in problems:
            print("CHECK FAILED: " + problem)
        return 1
    print("CHECK OK: DOL verified and report is current.")
    return 0


def main():
    parser = argparse.ArgumentParser(description="Generate the Vexx decomp progress dashboard.")
    parser.add_argument("--check", action="store_true", help="verify inputs without writing; exit nonzero on failure")
    args = parser.parse_args()
    if args.check:
        sys.exit(run_check())

    report = read_report()
    statuses = read_configured_statuses()
    totals = report.get("measures", {})
    game = next((c.get("measures", {}) for c in report.get("categories", []) if c.get("id") == "game"), {})
    game_total = integer(game, "total_code")
    game_matched = integer(game, "matched_code")
    spans = build_spans(report)
    units = [u for u in report.get("units", []) if "game" in u.get("metadata", {}).get("progress_categories", []) and not u.get("metadata", {}).get("auto_generated", False)]
    if len(statuses) != len(units):
        print("WARNING: configured statuses ({}) differ from report units ({}) — check configure.py parsing".format(
            len(statuses), len(units)), file=sys.stderr)
    starts = {name: (start, end) for name, start, end in read_splits()}
    unit_data = []
    for unit in units:
        meta, measures = unit.get("metadata", {}), unit.get("measures", {})
        name = unit.get("name", "").removeprefix("main/game/")
        size = integer(measures, "total_code")
        matched = integer(measures, "matched_code")
        fuzzy = float(measures["fuzzy_match_percent"]) if measures.get("fuzzy_match_percent") is not None else None
        source = meta.get("source_path", "")
        status = statuses.get(source.removeprefix("src/"), "NonMatching")
        key = "game/" + name
        address_int = starts[key][0] if key in starts else None
        unit_data.append({"name": name, "source": source, "status": status,
                          "size": size, "matched": matched, "fuzzy": fuzzy,
                          "matched_functions": integer(measures, "matched_functions"),
                          "functions": integer(measures, "total_functions"),
                          "address_int": address_int,
                          "address": "0x{:08X}".format(address_int) if address_int is not None else "",
                          "notes": (UNIT_NOTES / name).is_dir()})
    span_rows = []
    for span in spans:
        bar = max(0.0, min(100.0, span["percent"]))
        color = SPAN_COLORS[span["number"] - 1]
        span_rows.append('<article class="span-card" style="--span-color:{}">'
                         '<div class="span-heading"><span class="span-tag">SPAN {:02d}</span>'
                         '<span class="span-score">{:.2f}% <small>ObjDiff</small></span></div>'
                         '<h3>{}</h3><code>0x{:08X} – 0x{:08X}</code>'
                         '<div class="bar"><span style="width:{:.2f}%"></span></div>'
                         '<div class="span-metrics"><div><span>Reported matched</span><strong>{:,} / {:,} B</strong></div>'
                         '<div><span>Split coverage</span><strong>{:,} / {:,} B</strong></div>'
                         '<div><span>Complete-unit code</span><strong>{:,} B</strong></div>'
                         '<div><span>Units with markers</span><strong>{} / {}</strong></div></div></article>'.format(
                             color, span["number"], span["percent"], esc(span["title"]), span["start"], span["end"],
                             bar, span["matched_bytes"], span["reported_bytes"], span["split_bytes"],
                             span["end"] - span["start"], span["complete_bytes"], span["marked_units"], span["units"]))
    completed_units = sum(1 for unit in units
                          if statuses.get(unit.get("metadata", {}).get("source_path", "").removeprefix("src/")) == "Matching")
    partial_nonmatching = sum(1 for item in unit_data
                              if item["status"] == "NonMatching" and item["matched"] > 0)
    unstarted_nonmatching = sum(1 for item in unit_data
                                if item["status"] == "NonMatching" and item["matched"] == 0)
    pending = [item for item in unit_data if item["status"] != "Matching"]
    functions_matched = sum(u["matched_functions"] for u in unit_data)
    functions_pending_units = sum(u["matched_functions"] for u in pending)
    functions_total = sum(u["functions"] for u in unit_data)
    bands = [sum(1 for u in pending if u["fuzzy"] is not None and u["fuzzy"] < 80),
             sum(1 for u in pending if u["fuzzy"] is not None and 80 <= u["fuzzy"] < 90),
             sum(1 for u in pending if u["fuzzy"] is not None and 90 <= u["fuzzy"] < 100),
             sum(1 for u in pending if u["fuzzy"] is not None and u["fuzzy"] >= 100),
             sum(1 for u in pending if u["fuzzy"] is None)]
    band_labels = ["Below 80% similarity", "80–89.99% similarity", "90–99.99% similarity", "100% similarity, NonMatching", "Similarity unavailable"]
    band_colors = [COLOR_LOW, COLOR_MID, COLOR_HIGH, COLOR_FULL, COLOR_UNKNOWN]
    all_bands = [(completed_units, "Configured Matching", COLOR_MATCHING)] + list(zip(bands, band_labels, band_colors))
    status_segments = "".join('<span style="background:{};width:{}%"></span>'.format(color, count * 100 / len(units) if units else 0) for count, label, color in all_bands)
    status_legend = "".join('<span><i class="dot" style="background:{}"></i><b>{}</b> {}</span>'.format(color, count, esc(label)) for count, label, color in all_bands)
    status_description = ", ".join(str(count) + " " + label for count, label, color in all_bands)
    generated = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
    dol_text = dol_status()
    dol_ok = dol_text.startswith("OK")
    stale = report_is_stale()

    # History snapshot + trend (history is appended before rendering so the
    # current state is included in the sparklines).
    history = read_history()
    append_history({
        "time": generated,
        "matching_units": completed_units,
        "total_units": len(units),
        "matched_bytes": game_matched,
        "total_bytes": game_total,
        "functions_matched": functions_matched,
        "functions_total": functions_total,
        "dol": dol_text.split(" at generation time")[0],
        "spans": {str(span["number"]): [span["matched_bytes"], span["reported_bytes"]] for span in spans},
    })
    history = read_history()

    # Per-span progress trends for the treemap hover popups.
    span_trends = {}
    for entry in history:
        for number, pair in entry.get("spans", {}).items():
            matched, reported = pair
            if reported:
                span_trends.setdefault("span{:02d}".format(int(number)), []).append(round(100.0 * matched / reported, 2))

    map_svg = build_memory_map(spans, unit_data)
    pending_rows = build_pending(units, statuses)

    game_pct = "{:.2f}".format(100.0 * game_matched / game_total if game_total else 0.0)
    units_pct = "{:.1f}".format(100.0 * completed_units / len(units) if units else 0.0)
    content = (TEMPLATE
               .replace("@@GENERATED@@", esc(generated))
               .replace("@@REPORT_TIME@@", esc(timestamp(REPORT)))
               .replace("@@BANNERS@@", build_banners(dol_ok, stale))
               .replace("@@STATUS_DESCRIPTION@@", esc(status_description))
               .replace("@@STATUS_SEGMENTS@@", status_segments)
               .replace("@@STATUS_LEGEND@@", status_legend)
               .replace("@@UNITS_PCT@@", units_pct)
               .replace("@@GAME_PCT@@", game_pct)
               .replace("@@COLOR_MATCHING@@", COLOR_MATCHING)
               .replace("@@TREND@@", build_trend(history))
               .replace("@@GAME_MATCHED@@", "{:,}".format(game_matched))
               .replace("@@GAME_TOTAL@@", "{:,}".format(game_total))
               .replace("@@FN_MATCHED@@", "{:,}".format(functions_matched))
               .replace("@@FN_COMPLETE@@", "{:,}".format(functions_matched - functions_pending_units))
               .replace("@@FN_PARTIAL@@", "{:,}".format(functions_pending_units))
               .replace("@@FN_TOTAL@@", "{:,}".format(functions_total))
               .replace("@@UNITS_MATCHED@@", str(completed_units))
               .replace("@@UNIT_COUNT@@", str(len(units)))
               .replace("@@PARTIAL@@", str(partial_nonmatching))
               .replace("@@UNSTARTED@@", str(unstarted_nonmatching))
               .replace("@@DOL_SHORT@@", esc(dol_text.split(" at generation time")[0]))
               .replace("@@DOL_DETAIL@@", esc(dol_text))
               .replace("@@MAP_SVG@@", map_svg)
               .replace("@@MAP_SCRIPT@@", MAP_SCRIPT)
               .replace("@@SPAN_ROWS@@", "\n".join(span_rows))
               .replace("@@MAIN_SCRIPT@@", MAIN_SCRIPT)
               .replace("@@PENDING_SCRIPT@@", PENDING_SCRIPT))
    pending_html = pending_section(pending_rows).replace("@@TARGETS@@", next_targets_html(pending_rows))
    content = content.replace("@@PENDING_SECTION@@", pending_html)
    OUTPUT.write_text(content, encoding="utf-8")
    CSS_OUTPUT.write_text(CSS, encoding="utf-8")
    DATA_OUTPUT.write_text("window.DASHBOARD_UNITS=" + json.dumps(unit_data, ensure_ascii=False, separators=(",", ":")) + ";\n"
                           + "window.DASHBOARD_PENDING=" + json.dumps(pending_rows, ensure_ascii=False, separators=(",", ":")) + ";\n"
                           + "window.DASHBOARD_SPAN_TRENDS=" + json.dumps(span_trends, separators=(",", ":")) + ";\n",
                           encoding="utf-8")
    print("Generated {} ({} reported game units)".format(OUTPUT, len(units)))
    readme_stats = {
        "units_matched": completed_units, "units_total": len(units),
        "fn_matched": functions_matched, "fn_total": functions_total,
        "code_matched": game_matched, "code_total": game_total,
        "dol_ok": dol_ok, "report_date": timestamp(REPORT).split(" ")[0],
        "dol_units": integer(totals, "total_units"),
        "dol_functions": integer(totals, "total_functions"),
        "dol_code": integer(totals, "total_code"),
    }
    try:
        changed = update_readme_file(readme_stats)
        print("README.md progress {}".format("updated" if changed else "already current"))
    except ValueError as error:
        print("WARNING: README.md progress not updated: {}".format(error), file=sys.stderr)
    for span in spans:
        if span["excluded_edge_bytes"] or span["missing_sources"]:
            print("Span {}: {} edge bytes excluded, {} report/source entries unavailable".format(
                span["number"], span["excluded_edge_bytes"], span["missing_sources"]))
    if not dol_ok:
        print("WARNING: DOL verification failed: " + dol_text, file=sys.stderr)
    if stale:
        print("WARNING: report.json is older than src/game sources", file=sys.stderr)


if __name__ == "__main__":
    main()