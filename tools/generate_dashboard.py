#!/usr/bin/env python3
"""Generate the Phase 2 dashboard from the current build report and splits.

Adds (2026-12-19):
  - Memory map heat grid (address-space visual reference)
  - Progress history snapshots + trend sparklines (analysis-notes/dashboard-history.jsonl)
  - DOL verification / stale-report banners
  - Byte-weighted vs unit-count dual progress
  - Drill-down links to analysis-notes/units/<name>/ note folders
  - --check mode for CI (fails on stale report or DOL mismatch)

Adds (2026-12-22):
  - Rewrites the README.md progress badges and table with the same figures
    (see tools/readme_progress.py)

Adds (2026-12-25):
  - Naming phase: main panel of the overview and a tab with the new names
    (see tools/naming_progress.py). The decompilation figures are below it, smaller.
  - The pending tab lists the open functions; the map and the areas show names
  - History tab with a time slider (see tools/dashboard_history.py)
  - Pictures for README.md in docs/images/progress (see tools/readme_images.py)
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
import dashboard_history  # noqa: E402
from naming_progress import STEPS, read_files, read_naming, readable  # noqa: E402
import data_progress  # noqa: E402
from readme_images import DATA_COLORS, write_images  # noqa: E402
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


def build_spans(report, statuses):
    units = {u["name"].removeprefix("main/"): u for u in report.get("units", [])}
    entries = read_splits()
    result = []
    for number, start, end, title in SPANS:
        row = {"number": number, "start": start, "end": end, "title": title,
               "split_bytes": 0, "reported_bytes": 0, "matched_bytes": 0,
               "complete_bytes": 0, "units": 0,
               "missing_sources": 0, "complete_units": 0, "excluded_edge_bytes": 0}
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
            if not meta.get("source_path"):
                row["missing_sources"] += 1
            if statuses.get(meta.get("source_path", "").removeprefix("src/")) == "Matching":
                row["complete_units"] += 1
        row["percent"] = 100.0 * row["matched_bytes"] / row["reported_bytes"] if row["reported_bytes"] else 0.0
        result.append(row)
    return result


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


def floor_percent(value):
    """Two decimals, but 99.997 is shown as 99.99, never as 100."""
    return "{:.2f}%".format(value if value >= 100 else min(value, 99.99))


def whole_percent(value):
    """No decimals, but 99.9 is shown as 99, never as 100."""
    return "{:.0f}%".format(value if value >= 100 else min(value, 99))


def build_open(units, statuses):
    """Functions that the report does not call exact, and units with exact code that are not linked."""
    functions, unlinked = [], []
    for unit in units:
        source = unit.get("metadata", {}).get("source_path", "")
        linked = statuses.get(source.removeprefix("src/"), "NonMatching") == "Matching"
        name = unit.get("name", "").removeprefix("main/game/")
        found = [{"name": f["name"], "unit": name, "source": source, "linked": linked, "size": int(f["size"]),
                  "fuzzy": float(f.get("fuzzy_match_percent", 0.0)), "notes": (UNIT_NOTES / name).is_dir()}
                 for f in unit.get("functions", [])
                 if int(f.get("size", 0)) > 0 and float(f.get("fuzzy_match_percent", 0.0)) < 100.0]
        functions += found
        if not found and not linked:
            unlinked.append({"unit": name, "source": source, "size": integer(unit.get("measures", {}), "total_code")})
    functions.sort(key=lambda f: (f["linked"], -f["fuzzy"], f["size"]))
    return functions, unlinked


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


def map_layout(spans, unit_rows):
    """(sections, {key: (x, y, w, h)}) of the map, in a square of 1000 by 1000."""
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
        sections.append({"key": "other", "number": 0, "title": "SDK, libraries and other code",
                         "start": None, "end": None, "value": other_value,
                         "matched": sum(u["matched"] for u in outside), "reported": other_value,
                         "units": len(outside), "color": COLOR_UNKNOWN})
    for i, section in enumerate(sections):
        if section["color"] is None:
            section["color"] = SPAN_COLORS[section["number"] - 1]
    rects = squarify([(s["key"], s["value"]) for s in sections], 1000, 1000)
    return sections, {key: (rx, ry, rw, rh) for key, rx, ry, rw, rh in rects}


def build_memory_map(spans, unit_rows, naming=None):
    """One big square representing the whole DOL code space, divided into
    sections sized by each span's code bytes. Each section is filled from
    the bottom by its matched percentage, or by its share of named functions
    when naming is given. Hover data is attached for the tooltip script."""
    areas = {area["number"]: area for area in naming["areas"]} if naming else {}
    sections, rects = map_layout(spans, unit_rows)
    by_key = {s["key"]: s for s in sections}
    size = 1000
    parts = ['<svg class="memory-map" viewBox="0 0 {w} {h}" role="img" '
             'aria-label="Treemap of the game code divided into areas, filled by {what}" '
             'preserveAspectRatio="xMidYMid meet">'.format(w=size, h=size, what="named functions" if naming else "matched code")]
    for key, rx, ry, rw, rh in [(s["key"],) + rects[s["key"]] for s in sections]:
        section = by_key[key]
        pct = percent(section["matched"], section["reported"])
        area = areas.get(section["number"])
        if naming:
            pct = percent(area["named"], area["total"]) if area else 0.0
        color = section["color"]
        attrs = 'data-key="{key}" data-title="{title}" data-pct="{pct:.2f}" data-matched="{matched}" data-reported="{reported}" data-units="{units}"'.format(
            key=key, title=esc(section["title"]), pct=pct, matched=section["matched"],
            reported=section["reported"], units=section["units"])
        if area:
            attrs += ' data-named="{named}" data-functions="{total}"'.format(**area)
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
            cx=cx, y=ry + rh / 2 - 8, n=section["number"]) if section["number"] else "")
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
# Naming phase
# ---------------------------------------------------------------------------

NAMING_KINDS = [("before", "Known before this phase", COLOR_MATCHING), ("ps2", "Recovered from the PS2 build", "#4b83df"),
                ("inferred", "Inferred (our own name)", COLOR_MID), ("other", "Other evidence", COLOR_FULL)]
STEP_STATES = {"done": "Done", "current": "Now", "next": "Next"}


def percent(part, whole):
    return 100.0 * part / whole if whole else 0.0


def naming_bar(naming):
    counts, total = naming["counts"], naming["total"]
    kinds = [k for k in NAMING_KINDS if k[0] != "other" or counts["other"]]
    segments = "".join('<span style="background:{};width:{:.3f}%"></span>'.format(color, percent(counts[key], total))
                       for key, _, color in kinds)
    legend = "".join('<span><i class="dot" style="background:{}"></i><b>{:,}</b> {}</span>'.format(color, counts[key], esc(label))
                     for key, label, color in kinds)
    if naming["named"] < total:
        legend += '<span><i class="dot dot-empty"></i><b>{:,}</b> Still an address (fn_…)</span>'.format(total - naming["named"])
    label = ", ".join("{} {}".format(counts[key], text) for key, text, _ in kinds)
    return ('<div class="status-track naming-track" role="img" aria-label="{}">{}</div><div class="status-legend">{}</div>'
            .format(esc(label), segments, legend))


def naming_steps():
    return '<ol class="naming-steps">' + "".join(
        '<li class="step-{state}"{now}><span class="step-state">{label}</span><b>Step{s} {number}</b>{title}</li>'.format(
            state=state, now=' aria-current="step"' if state == "current" else "", label=STEP_STATES[state],
            s="s" if "–" in number else "", number=number, title=esc(title))
        for number, title, state in STEPS) + "</ol>"


def naming_areas(naming):
    rows = []
    for area in naming["areas"]:
        pct = percent(area["named"], area["total"])
        color = SPAN_COLORS[area["number"] - 1] if area["number"] else COLOR_UNKNOWN
        rows.append('<li><span class="area-name">{title}</span><span class="area-count">{named:,} / {total:,}</span>'
                    '<div class="bar" style="--span-color:{color}"><span style="width:{pct:.2f}%"></span></div>'
                    '<b class="area-pct">{shown}</b></li>'.format(shown=whole_percent(pct),
                        title=esc(area["title"]), named=area["named"], total=area["total"], color=color, pct=pct))
    return '<ul class="naming-areas">' + "".join(rows) + "</ul>"


def data_overview(data):
    """Data inside main.dol that the source defines."""
    rows = "".join('<li><span class="area-name">{title} <small>{about}</small></span><span class="area-count">{done:,} / {total:,} KB</span>'
                   '<div class="bar" style="--span-color:{color}"><span style="width:{pct:.2f}%"></span></div><b class="area-pct">{shown}</b></li>'.format(shown=whole_percent(percent(k["done"], k["total"])),
                       title=esc(k["title"]), about=esc(k["about"]), done=round(k["done"] / 1000), total=round(k["total"] / 1000),
                       color=DATA_COLORS[k["key"]], pct=percent(k["done"], k["total"])) for k in data["kinds"])
    kept = "; ".join("{} ({:,} bytes)".format(what, size) for _, size, what in data_progress.KEPT_OUT)
    return ('<div class="naming-data"><h3>Data inside the program</h3>'
            '<p class="data-figure"><strong>{pct:.1f}%</strong> <span><b>{done:,}</b> of {total:,} KB of data are defined in the source. '
            '{rest}</span></p>'
            '<ul class="naming-areas data-kinds">{rows}</ul>'
            '<p class="naming-also"><b>Not in this total:</b> {kept_kb:,} KB of finished content that stays in the owner’s copy on purpose: {kept}. '
            'Levels, sounds and other files of the disc are not counted either.</p></div>').format(
                pct=percent(data["done"], data["total"]), done=round(data["done"] / 1000), total=round(data["total"] / 1000),
                rest="" if data["done"] == data["total"] else "The build takes the rest from the owner’s copy of the game.", rows=rows, kept_kb=round(data["kept_out"] / 1000), kept=esc(kept))


def files_overview(files, units, most_units):
    """The original source files that are one source file here again (step 6)."""
    kinds = [("joined", "One file with its own name", COLOR_MATCHING), ("rename", "One file with our name: the original name is not known, or only from the PS2 version", COLOR_HIGH),
             ("join", "In pieces, still to join", COLOR_MID), ("split", "Mixed with other files, still to split", COLOR_LOW),
             ("border", "In pieces: nothing shows where the original file ended", COLOR_MID)]
    kinds = [kind for kind in kinds if files[kind[0]]]
    segments = "".join('<span style="background:{};width:{:.3f}%"></span>'.format(color, percent(files[key], files["total"]))
                       for key, _, color in kinds)
    legend = "".join('<span><i class="dot" style="background:{}"></i><b>{:,}</b> {}</span>'.format(color, files[key], esc(label))
                     for key, label, color in kinds)
    label = ", ".join("{} {}".format(files[key], text) for key, text, _ in kinds)
    return ('<div class="naming-data"><h3>Original source files</h3>'
            '<p class="data-figure"><strong>{pct:.1f}%</strong> <span><b>{whole:,}</b> of {total:,} source files of the original game are one file here again. '
            'The pieces of the matching phase are joined into them: <b>{units:,}</b> source units are left of {most:,}.</span></p>'
            '<div class="status-track naming-track" role="img" aria-label="{label}">{segments}</div><div class="status-legend">{legend}</div></div>').format(
                pct=percent(files["whole"], files["total"]), whole=files["whole"], total=files["total"], units=units, most=most_units,
                label=esc(label), segments=segments, legend=legend)


def naming_overview(naming, history, data, files):
    values = [percent(e["functions_named"], e["functions_nameable"]) for e in history if e.get("functions_nameable")]
    return ('<div class="naming-hero"><div class="naming-head"><div><span class="eyebrow">Current phase</span>'
            '<h2>From matching code to readable source</h2></div>'
            '<div class="naming-trend"><span class="card-label">Trend</span>{trend}</div></div>'
            '<div class="naming-figure"><strong>{pct:.1f}%</strong><p><b>{named:,}</b> of {total:,} functions have a name. '
            '{left}</p></div>{bar}{steps}'
            '<h3>Names by area of the game</h3>{areas}{data}{files}'
            '<p class="naming-also"><b>Names still to come:</b> {on:,} of {ot:,} data objects have a name.</p>'
            '</div>').format(
        trend=sparkline(values, color=COLOR_MATCHING), pct=percent(naming["named"], naming["total"]),
        named=naming["named"], total=naming["total"], left="<b>{:,}</b> are still called by their address.".format(naming["total"] - naming["named"]) if naming["named"] < naming["total"] else "None is called by its address any more.", bar=naming_bar(naming),
        steps=naming_steps(), areas=naming_areas(naming), data=data_overview(data),
        files=files_overview(files, naming["files_total"], max(e.get("total_units", 0) for e in history)), on=naming["objects_named"], ot=naming["objects_total"])


def naming_section(naming):
    spans = "".join('<option value="{}">{}</option>'.format(a["number"], esc(a["title"])) for a in naming["areas"])
    return ('<section id="naming"><div class="section-heading"><h2>New names</h2><span class="eyebrow">{n:,} functions named in this phase</span></div>'
            '<p class="section-copy">Every function that got its name in the naming phase, with the evidence from tools/names/names.tsv. '
            '<b>PS2</b>: the original name, recovered from the PS2 build. <b>INFERRED</b>: not recovered; at least part of the name is ours. '
            'Confidence says how well the evidence supports the name.</p>'
            '<div class="panel"><div class="filters"><label>Search <input id="n-search" type="search" placeholder="Name, address or evidence"></label>'
            '<label>Source <select id="n-evidence"><option value="">All</option><option>PS2</option><option>INFERRED</option></select></label>'
            '<label>Confidence <select id="n-confidence"><option value="">All</option><option>high</option><option>medium</option><option>low</option></select></label>'
            '<label>Area <select id="n-span"><option value="">All</option>{spans}</select></label></div>'
            '<p id="n-count" role="status"></p><div class="table-wrap"><table class="names-table"><thead><tr><th>Name</th><th>Address</th><th>Source</th>'
            '<th>Confidence</th><th>Evidence</th></tr></thead><tbody id="n-rows"></tbody></table></div>'
            '<div class="pager"><button type="button" id="n-prev">Previous</button><span id="n-page" aria-live="polite"></span>'
            '<button type="button" id="n-next">Next</button></div></div></section>').format(n=len(naming["rows"]), spans=spans)


NAMING_SCRIPT = r"""
(function(){
const data=window.DASHBOARD_NAMES||[];const $=id=>document.getElementById(id);
const body=$('n-rows'),search=$('n-search'),evidence=$('n-evidence'),confidence=$('n-confidence'),span=$('n-span'),count=$('n-count'),prev=$('n-prev'),next=$('n-next'),label=$('n-page');
function el(tag,cls,text){const e=document.createElement(tag);if(cls)e.className=cls;if(text!=null)e.textContent=text;return e}
function row(u){const tr=document.createElement('tr');const add=(...c)=>{const td=document.createElement('td');td.append(...c);tr.appendChild(td)};
 const n=[el('span',null,u.name)];if(u.symbol!==u.name)n.push(el('code',null,u.symbol));add(...n);add(el('code',null,u.address));
 add(el('span','state name-'+u.evidence.toLowerCase(),u.evidence));add(u.confidence);add(u.note);return tr}
let page=0;const pageSize=25;
function update(){const q=search.value.toLowerCase();const f=data.filter(u=>(u.name+' '+u.symbol+' '+u.address+' '+u.note).toLowerCase().includes(q)&&(!evidence.value||u.evidence===evidence.value)&&(!confidence.value||u.confidence===confidence.value)&&(!span.value||String(u.span)===span.value));
 const pages=Math.max(1,Math.ceil(f.length/pageSize));page=Math.min(page,pages-1);body.replaceChildren(...f.slice(page*pageSize,(page+1)*pageSize).map(row));
 count.textContent=f.length.toLocaleString()+' of '+data.length.toLocaleString()+' names';label.textContent='Page '+(page+1)+' of '+pages;prev.disabled=page===0;next.disabled=page>=pages-1}
const reset=()=>{page=0;update()};search.addEventListener('input',reset);[evidence,confidence,span].forEach(e=>e.addEventListener('change',reset));
prev.addEventListener('click',()=>{page--;update()});next.addEventListener('click',()=>{page++;update()});update();
})();
"""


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


def open_section(functions, unlinked):
    if not functions and not unlinked:
        return ('<section id="pending"><div class="section-heading"><h2>Open functions</h2><span class="eyebrow">None</span></div>'
                '<div class="panel"><p class="section-copy"><b>Every function matches.</b> The whole program compiles to the retail instructions, and all units are linked '
                'from this source. A function appears here again only when a change breaks it.</p>'
                '<p class="section-copy">Some functions contain assembly, as the original did (<a href="../docs/asm-exceptions.md">list and evidence</a>). Others match only with a small guess '
                'that a port can drop (<a href="../AGENTS.md">list in the project rules</a>). Ordinary C++ in place of such a guess is welcome.</p></div></section>')
    waiting = [f for f in functions if not f["linked"]]
    linked = [f for f in functions if f["linked"]]
    rows = []
    for f in functions:
        unit = '<a href="../{}">{}</a>'.format(esc(f["source"]), esc(f["unit"]))
        if f["notes"]:
            unit += '<a class="tag" href="units/{}/index.md">notes</a>'.format(esc(f["unit"]))
        state = ('<span class="state state-linked">Linked</span>' if f["linked"]
                 else '<span class="state state-open">Open</span>')
        rows.append('<tr><td>{}{}</td><td>{}</td><td class="num">{:,}</td><td class="num">{}</td><td>{}</td></tr>'.format(
            esc(readable(f["name"])), "<code>{}</code>".format(esc(f["name"])) if readable(f["name"]) != f["name"] else "", unit,
            f["size"] // 4, floor_percent(f["fuzzy"]), state))
    note = ""
    if linked:
        note += ('<p class="section-copy"><b>Linked</b> functions are part of the verified image. They contain approved assembly '
                 '(<a href="../docs/asm-exceptions.md">list and evidence</a>), and the report shows them just below 100%.</p>')
    for u in unlinked:
        note += ('<p class="section-copy"><b><a href="../{src}">{unit}</a></b>: all code is exact ({size:,} bytes), but the unit is not linked yet. '
                 'See its <a href="units/{unit}/index.md">notes</a> for what is missing.</p>').format(
                     src=esc(u["source"]), unit=esc(u["unit"]), size=u["size"])
    cards = [("Open functions", str(len(waiting)), "Not yet exact in pure C++98"),
             ("Units they are in", str(len({f["unit"] for f in waiting})), "Each keeps the retail code in the image until it is exact"),
             ("Open code", "{:,} B".format(sum(f["size"] for f in waiting)), "Size of the open functions, exact instructions included")]
    return ('<section id="pending"><div class="section-heading"><h2>Open functions</h2><span class="eyebrow">Not exact yet</span></div>'
            '<p class="section-copy">The last functions whose C++ does not compile to exactly the retail instructions. Most differ in register choice or '
            'instruction order only. Similarity ranks them; it is not proof of a match.</p><div class="cards">{cards}</div>'
            '<div class="panel" style="margin-top:1rem"><div class="table-wrap"><table class="open-table"><thead><tr><th>Function</th><th>Unit</th>'
            '<th class="num">Instructions</th><th class="num">Similarity</th><th>State</th></tr></thead><tbody>{rows}</tbody></table></div>{note}</div></section>').format(
        cards="".join('<div class="card"><span class="card-label">{}</span><strong class="metric">{}</strong><span class="card-note">{}</span></div>'.format(
            esc(a), esc(b), esc(c)) for a, b, c in cards), rows="".join(rows), note=note)


def evidence_links():
    groups = [
        ("Naming phase", [("sessions/2026-12-25-naming-phase.md", "Naming plan and results"), ("../tools/names/names.tsv", "Every new name with its evidence"),
                          ("sessions/2026-12-17-ps2-name-matcher.md", "How PS2 names are matched, and how accurate it is")]),
        ("Matching", [("units/", "Notes for each unit"),
                      ("evidence/compiler-lever-playbook.md", "Compiler lever playbook"), ("../docs/matching-method.md", "Matching method")]),
        ("Exceptions to the rules", [("../AGENTS.md", "Project rules and approved exceptions"), ("../docs/asm-exceptions.md", "Functions with approved assembly"),
                                     ("sessions/2026-12-24-exception-review.md", "Review of the exceptions")]),
        ("Archive", [("decomp_progress_dashboard-2026-12-25.html", "Dashboard of the matching phase, 2026-12-25")]),
    ]
    out = []
    for title, links in groups:
        items = []
        for target, label in links:
            if not (OUTPUT.parent / target).exists():
                print("WARNING: evidence link does not exist: {}".format(target), file=sys.stderr)
                continue
            items.append('<li><a href="{}">{}</a></li>'.format(target, esc(label)))
        out.append('<h3>{}</h3><ul class="evidence-list">{}</ul>'.format(esc(title), "".join(items)))
    return "".join(out)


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
document.querySelectorAll('#map .map-section').forEach(function(g){
 const d=g.dataset;
 g.addEventListener('mousemove',function(e){
  const num=d.key==='other'?'OTHER':('AREA '+d.key.slice(4));
  const addr=(d.start&&d.end)?('0x'+(+d.start).toString(16).toUpperCase().padStart(8,'0')+' – 0x'+(+d.end).toString(16).toUpperCase().padStart(8,'0')):'units outside the ten areas';
  tip.innerHTML='<div class="tip-title">'+num+' · '+d.title+'</div>'
   +'<div class="tip-muted">'+addr+'</div>'
   +posBar(d.start,d.end,d.spaceStart,d.spaceEnd)
   +(d.functions?'<div class="tip-row"><span>Functions with a name</span><b>'+(+d.named).toLocaleString()+' / '+(+d.functions).toLocaleString()+' ('+d.pct+'%)</b></div>':'')
   +(d.functions?'':'<div class="tip-row"><span>Matched code</span><b>'+kb(+d.matched)+' / '+kb(+d.reported)+' ('+d.pct+'%)</b></div>')
   +'<div class="tip-row"><span>Units</span><b>'+d.units+'</b></div>'
   +(d.functions?'':'<div class="tip-graph">'+spark(trends[d.key]||[],200,40,'#345f9c')+'</div>');
  tip.hidden=false;
  const pad=14,x=e.clientX+pad,y=e.clientY+pad;
  const r=tip.getBoundingClientRect();
  tip.style.left=(x+r.width>window.innerWidth?e.clientX-r.width-pad:x)+'px';
  tip.style.top=(y+r.height>window.innerHeight?e.clientY-r.height-pad:y)+'px';
 });
 g.addEventListener('mouseleave',function(){tip.hidden=true});
});
document.querySelectorAll('[data-map]').forEach(function(b){b.addEventListener('click',function(){
 document.querySelectorAll('[data-map]').forEach(o=>o.setAttribute('aria-pressed',String(o===b)));
 document.querySelectorAll('[data-map-view]').forEach(v=>{v.hidden=v.dataset.mapView!==b.dataset.map});
})});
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
<nav class="nav" role="tablist" aria-label="Dashboard sections"><a id="tab-overview" role="tab" aria-controls="overview" aria-selected="true" href="#overview">Overview</a><a id="tab-naming" role="tab" aria-controls="naming" aria-selected="false" tabindex="-1" href="#naming">Names</a><a id="tab-history" role="tab" aria-controls="history" aria-selected="false" tabindex="-1" href="#history">History</a><a id="tab-map" role="tab" aria-controls="map" aria-selected="false" tabindex="-1" href="#map">Progress map</a><a id="tab-spans" role="tab" aria-controls="spans" aria-selected="false" tabindex="-1" href="#spans">Areas</a><a id="tab-source-units" role="tab" aria-controls="source-units" aria-selected="false" tabindex="-1" href="#source-units">Game units</a><a id="tab-pending" role="tab" aria-controls="pending" aria-selected="false" tabindex="-1" href="#pending">Open functions</a><a id="tab-evidence" role="tab" aria-controls="evidence" aria-selected="false" tabindex="-1" href="#evidence">Evidence</a></nav>
<main>@@BANNERS@@
<section id="overview">
@@NAMING_OVERVIEW@@
<div class="decomp"><div class="section-heading"><h2>Decompilation</h2><span class="eyebrow">@@GAME_PCT@@% of the code matches retail</span></div>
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
<p class="section-copy">Similarity bands apply to NonMatching units and use the last ObjDiff report. Similarity is not an exact-byte match or proof of recovered behavior. Unit counts change when files are split; regenerate the report to include recent work.</p></div></div>

</section>
@@NAMING_SECTION@@
@@HISTORY_SECTION@@
<section id="map"><div class="section-heading"><h2>Progress map</h2><div class="map-switch" role="group" aria-label="What the map shows"><button type="button" data-map="names" aria-pressed="true">Names</button><button type="button" data-map="code" aria-pressed="false">Matched code</button></div></div>
<p class="section-copy">The square is the code of the whole game image. The size of a section is its share of the code, and its fill rises from the bottom with the progress: functions that have a name, or code bytes that match retail. Point at a section for its figures. The gray section holds the units outside the ten areas.</p>
<div class="panel"><div class="map-scroll" data-map-view="names">@@MAP_NAMES@@</div><div class="map-scroll" data-map-view="code" hidden>@@MAP_SVG@@</div></div></section>
<section id="spans"><div class="section-heading"><h2>Areas of the game</h2><span class="eyebrow">10 address ranges</span></div><p class="section-copy">The game code in ten planning areas, by address (the start is included, the end is not). The bar shows how many functions have a name. The SDK, the libraries and the code between the areas are not listed here; the overview counts them.</p>
<div class="span-grid">@@SPAN_ROWS@@</div></section>
<section id="source-units"><div class="section-heading"><h2>Game source units</h2><span class="eyebrow">@@UNIT_COUNT@@ configured units</span></div><p class="section-copy">A unit is one source file. <b>Matching</b> units are linked into the image that is checked against retail; for a <b>NonMatching</b> unit the image still uses the retail code. The other figures are from the last ObjDiff report.</p><div class="panel"><div class="filters">
<label>Search <input id="search" type="search" placeholder="Name or source path"></label>
<label>Status <select id="status"><option value="">All</option><option>Matching</option><option>NonMatching</option></select></label>
<label>Sort <select id="sort"><option value="name">Name</option><option value="remaining">Most unmatched reported bytes</option><option value="size">Largest code size</option></select></label></div>
<p id="count" role="status"></p><div class="table-wrap"><table><thead><tr><th>Unit</th><th>Configuration</th><th>Code bytes</th><th>ObjDiff matched bytes</th><th>Matched functions</th><th>Fuzzy similarity</th><th>Source</th></tr></thead><tbody id="units"></tbody></table></div><div class="pager"><button type="button" id="previous-page">Previous</button><span id="page-label" aria-live="polite"></span><button type="button" id="next-page">Next</button></div></div></section>
@@PENDING_SECTION@@
<section id="evidence"><div class="section-heading"><h2>Evidence and verification</h2><span class="eyebrow">Phases, checks and notes</span></div>
<div class="phase-roadmap" aria-label="Project phases">
<article class="phase-card done"><div class="phase-step"><span class="phase-index">Phase 1</span><span class="phase-state">Established</span></div><h3>Foundation &amp; coverage</h3><p>Target build, split map, and retail fallback are in place for GJXP51.</p></article>
<article class="phase-card done"><div class="phase-step"><span class="phase-index">Phase 2</span><span class="phase-state">@@PHASE2_STATE@@</span></div><h3>Recover source code</h3><p>@@FN_MATCHED@@ of @@FN_TOTAL@@ functions compile to the retail instructions.</p></article>
<article class="phase-card current" aria-current="step"><div class="phase-step"><span class="phase-index">Phase 3</span><span class="phase-state">Current phase</span></div><h3>Names and classes</h3><p>Recover the original names from the PS2 build and build real classes with named fields. The data is in the source. The image stays equal to retail.</p></article>
<article class="phase-card"><div class="phase-step"><span class="phase-index">Phase 4</span><span class="phase-state">End goal</span></div><h3>Ready for ports</h3><p>Readable source that developers can build for other platforms.</p></article>
</div>
<h3>What every change must pass</h3><ul class="gates"><li><b>Exact functions:</b> each function of a linked unit has the retail instructions, checked with relocations.</li><li><b>Exact image:</b> the linked main.dol has the retail SHA-1.</li><li><b>Clean source:</b> no assembly, register pins or tricks outside the approved exceptions.</li><li><b>Honest names:</b> a name that was not recovered is marked INFERRED.</li></ul>
@@EVIDENCE_LINKS@@
<p class="section-copy">This page checks the image SHA-1 and the age of the report when it is generated. It does not run the unit checks or the tool tests.</p></section></main></div>
<script src="dashboard-data.js"></script>
<script>@@MAIN_SCRIPT@@</script>
<div id="map-tip" class="map-tip" hidden></div>
<script>@@MAP_SCRIPT@@</script>
<script>@@NAMING_SCRIPT@@</script>
<script>@@HISTORY_SCRIPT@@</script></body></html>"""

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
.evidence-list{display:flex;gap:.75rem;flex-wrap:wrap;padding:0;list-style:none}.evidence-list a{display:block;padding:.65rem 1rem;background:var(--accent-soft);border-radius:99px;text-decoration:none;font-size:.86rem;font-weight:600;color:var(--accent)}.muted{color:var(--muted)}
.pager{display:flex;align-items:center;gap:.8rem;margin-top:1rem;flex-wrap:wrap}.pager button{padding:.4rem 1rem}.pager button:disabled{opacity:.45;cursor:default}
.naming-hero{background:var(--surface);border:1px solid var(--border);border-top:4px solid #43856f;border-radius:1rem;box-shadow:var(--shadow);padding:1.5rem 1.6rem}.naming-head{display:flex;justify-content:space-between;gap:1rem;flex-wrap:wrap}.naming-head h2{font-size:1.5rem;margin-top:.7rem}.naming-trend svg{display:block;margin-top:.3rem}.naming-figure{display:flex;align-items:center;gap:1.4rem;flex-wrap:wrap;margin:.6rem 0 .9rem}.naming-figure strong{font-size:clamp(3rem,8vw,4.6rem);line-height:1;letter-spacing:-.05em;font-variant-numeric:tabular-nums}.naming-figure p{margin:0;max-width:26rem;color:var(--muted)}.naming-figure b{color:var(--text)}.naming-track{height:20px}.dot-empty{background:var(--bar);border:1px solid var(--muted)}
.naming-steps{list-style:none;display:grid;grid-template-columns:repeat(6,minmax(0,1fr));gap:.7rem;margin:1.4rem 0;padding:0}.naming-steps li{border-top:3px solid var(--border);padding:.6rem 0 0;font-size:.82rem;color:var(--muted)}.naming-steps b{display:block;color:var(--text)}.step-state{float:right;font-size:.68rem;font-weight:750}.naming-steps .step-done{border-color:#43856f}.naming-steps .step-current{border-color:var(--accent)}.step-current .step-state{color:var(--accent)}
.naming-hero h3{font-size:.95rem;margin:1.2rem 0 .5rem}.naming-data{border-top:1px solid var(--border);margin-top:1.3rem}.data-figure{display:flex;gap:.9rem;align-items:center;margin:.2rem 0 .9rem}.data-figure strong{font-size:1.9rem;letter-spacing:-.03em}.data-figure span{font-size:.86rem;color:var(--muted)}.data-figure b{color:var(--text)}.area-name small{color:var(--muted)}.data-kinds{grid-template-columns:1fr}.naming-areas{list-style:none;margin:0;padding:0;display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:.7rem 2.2rem}.naming-areas li{display:grid;grid-template-columns:1fr auto 2.8rem;gap:.1rem .7rem;align-items:center;font-size:.84rem}.naming-areas .bar{grid-column:1/3;margin:0}.area-count{color:var(--muted);font-variant-numeric:tabular-nums}.area-pct{grid-column:3;grid-row:1/3;text-align:right;font-variant-numeric:tabular-nums}.naming-also{margin:1.2rem 0 0;font-size:.82rem;color:var(--muted)}
.decomp{margin-top:2rem}.decomp h2{font-size:1.05rem}.decomp .cards{grid-template-columns:repeat(6,minmax(0,1fr));gap:.6rem;margin-top:.7rem}.decomp .card{padding:.7rem .8rem;border-top:1px solid var(--border)}.decomp .card-label{font-size:.63rem;display:block;line-height:1.35}.decomp strong.metric{font-size:1.02rem;margin:.25rem 0}.decomp .card-note{font-size:.68rem;display:block;line-height:1.4;overflow-wrap:anywhere}.decomp .status-overview{padding:.85rem 1rem;margin-top:.6rem}.decomp .status-track{height:7px}.decomp .status-title{font-size:.75rem;margin-bottom:.35rem}.decomp .section-copy{font-size:.76rem;margin:.6rem 0 0}
.name-ps2{background:#e6effd;color:#2f5f9e}.name-inferred{background:var(--warning);color:#80560c}:root[data-theme="dark"] .name-ps2{background:#26374f;color:#a9c7ff}:root[data-theme="dark"] .name-inferred{color:#f0c987}.names-table td:first-child code{display:block;font-weight:400;color:var(--muted)}.names-table td:first-child{min-width:14rem;overflow-wrap:anywhere}
.filters .check{flex-direction:row;align-items:center;gap:.5rem;min-height:44px}.filters .check input{min-height:auto;width:1.1rem;height:1.1rem}
.open-table .num{text-align:right;font-variant-numeric:tabular-nums}.open-table td:first-child code{display:block;font-weight:400;color:var(--muted)}.open-table td:first-child{overflow-wrap:anywhere;min-width:14rem}.gates{padding-left:1.2rem;font-size:.9rem}.gates li{margin:.35rem 0}#evidence h3{font-size:.95rem;margin:1.4rem 0 .5rem}.map-switch{display:flex;gap:.4rem}.map-switch button{min-height:36px;padding:.3rem .9rem;font-size:.82rem}.map-switch button[aria-pressed="true"]{background:var(--accent);color:var(--bg);border-color:var(--accent)}
.state{display:inline-block;padding:.15rem .55rem;border-radius:99px;font-size:.72rem;font-weight:700}.state-open{background:#e6effd;color:#2f5f9e}.state-linked{background:#e2f3ea;color:#25734f}:root[data-theme="dark"] .state-open{background:#26374f;color:#a9c7ff}:root[data-theme="dark"] .state-linked{background:#1f3d30;color:#9fdcbc}
.tag{display:inline-block;margin-left:.35rem;padding:.05rem .4rem;border-radius:.35rem;font-size:.66rem;font-weight:700;background:var(--accent-soft);color:var(--accent);text-decoration:none}
.phase-roadmap{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:.8rem;margin:1.35rem 0 1.6rem}.phase-card{position:relative;padding:1rem 1rem 1rem 1.15rem;background:var(--surface);border:1px solid var(--border);border-radius:.9rem;box-shadow:var(--shadow)}.phase-card:before{content:"";position:absolute;left:0;top:.8rem;bottom:.8rem;width:3px;background:var(--border);border-radius:0 4px 4px 0}.phase-card.done:before{background:#43856f}.phase-card.current{background:var(--accent-soft);border:2px solid var(--accent);padding:.94rem 1.05rem}.phase-card.current:before{background:var(--accent)}.phase-step{display:flex;justify-content:space-between;gap:.5rem;margin-bottom:.45rem}.phase-index{font-size:.68rem;font-weight:800;letter-spacing:.08em;color:var(--muted);text-transform:uppercase}.phase-state{font-size:.65rem;font-weight:750;border-radius:99px;padding:.2rem .5rem;background:var(--bg);color:var(--muted);white-space:nowrap}.phase-card.done .phase-state{color:#26745e;background:#e4f3ec}.phase-card.current .phase-state{color:var(--accent);background:var(--surface)}.phase-card h3{font-size:.92rem;margin:.1rem 0 .35rem;line-height:1.3}.phase-card p{font-size:.76rem;color:var(--muted);line-height:1.45;margin:0}
@media(max-width:1100px){.decomp .cards{grid-template-columns:repeat(3,minmax(0,1fr))}}@media(max-width:760px){.naming-steps,.naming-areas{grid-template-columns:1fr}.decomp .cards{grid-template-columns:repeat(2,minmax(0,1fr))}}@media(max-width:900px){.cards{grid-template-columns:repeat(2,minmax(0,1fr))}.phase-roadmap{grid-template-columns:repeat(2,minmax(0,1fr))}}@media(max-width:600px){.cards,.span-grid,.dual-row{grid-template-columns:1fr}.topbar{align-items:flex-start}h1{font-size:1.45rem}.nav a{padding:.5rem .75rem}.filters{display:grid;grid-template-columns:1fr}input[type=search]{min-width:0}.status-legend{display:grid;grid-template-columns:1fr 1fr}.phase-roadmap{grid-template-columns:1fr;gap:.6rem}}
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
    spans = build_spans(report, statuses)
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
    naming = read_naming(SPANS, [Path(name).stem for name in statuses])
    named = {area["number"]: area for area in naming["areas"]}
    span_rows = []
    for span in spans:
        area = named[span["number"]]
        names_pct = percent(area["named"], area["total"])
        span_rows.append('<article class="span-card" style="--span-color:{}">'
                         '<div class="span-heading"><span class="span-tag">AREA {:02d}</span>'
                         '<span class="span-score">{} <small>named</small></span></div>'
                         '<h3>{}</h3><code>0x{:08X} – 0x{:08X}</code>'
                         '<div class="bar"><span style="width:{:.2f}%"></span></div>'
                         '<div class="span-metrics"><div><span>Functions with a name</span><strong>{:,} / {:,}</strong></div>'
                         '<div><span>Code matched</span><strong>{} ({:,} / {:,} B)</strong></div>'
                         '<div><span>Complete units</span><strong>{:,} / {:,}</strong></div>'
                         '<div><span>Complete-unit code</span><strong>{:,} B</strong></div></div></article>'.format(
                             SPAN_COLORS[span["number"] - 1], span["number"], whole_percent(names_pct), esc(span["title"]), span["start"], span["end"],
                             names_pct, area["named"], area["total"], floor_percent(span["percent"]), span["matched_bytes"], span["reported_bytes"],
                             span["complete_units"], span["units"], span["complete_bytes"]))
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
    data = data_progress.measure(report)
    files = read_files()
    append_history({
        "time": generated,
        "matching_units": completed_units,
        "total_units": len(units),
        "matched_bytes": game_matched,
        "total_bytes": game_total,
        "functions_matched": functions_matched,
        "functions_total": functions_total,
        "functions_named": naming["named"],
        "functions_nameable": naming["total"],
        "names": naming["counts"],
        "data": [data["done"], data["total"]],
        "data_kept_out": data["kept_out"],  # not in the total above
        "files": [files["whole"], files["total"]],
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

    game_pct = "{:.2f}".format(100.0 * game_matched / game_total if game_total else 0.0)
    units_pct = "{:.1f}".format(100.0 * completed_units / len(units) if units else 0.0)
    content = (TEMPLATE
               .replace("@@NAMING_OVERVIEW@@", naming_overview(naming, history, data, files))
               .replace("@@NAMING_SECTION@@", naming_section(naming))
               .replace("@@NAMING_SCRIPT@@", NAMING_SCRIPT)
               .replace("@@HISTORY_SECTION@@", dashboard_history.SECTION.replace("@@HISTORY_MAP@@", map_svg))
               .replace("@@HISTORY_SCRIPT@@", dashboard_history.SCRIPT)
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
               .replace("@@MAP_NAMES@@", build_memory_map(spans, unit_data, naming))
               .replace("@@MAP_SVG@@", map_svg)
               .replace("@@MAP_SCRIPT@@", MAP_SCRIPT)
               .replace("@@SPAN_ROWS@@", "\n".join(span_rows))
               .replace("@@MAIN_SCRIPT@@", MAIN_SCRIPT)
               .replace("@@PHASE2_STATE@@", "Complete" if functions_matched == functions_total else "Nearly complete")
               .replace("@@PENDING_SECTION@@", open_section(*build_open(units, statuses)))
               .replace("@@EVIDENCE_LINKS@@", evidence_links()))
    OUTPUT.write_text(content, encoding="utf-8")
    CSS_OUTPUT.write_text(CSS + dashboard_history.CSS.lstrip("\n"), encoding="utf-8")
    DATA_OUTPUT.write_text("window.DASHBOARD_UNITS=" + json.dumps(unit_data, ensure_ascii=False, separators=(",", ":")) + ";\n"
                           + "window.DASHBOARD_SPAN_TRENDS=" + json.dumps(span_trends, separators=(",", ":")) + ";\n"
                           + "window.DASHBOARD_HISTORY=" + json.dumps(dashboard_history.compact(history), separators=(",", ":")) + ";\n"
                           + "window.DASHBOARD_NAMES=" + json.dumps(naming["rows"], ensure_ascii=False, separators=(",", ":")) + ";\n",
                           encoding="utf-8")
    print("Generated {} ({} reported game units)".format(OUTPUT, len(units)))
    sections, rects = map_layout(spans, unit_data)
    write_images((functions_matched, functions_total), naming, data, files, STEPS, NAMING_KINDS, [COLOR_UNKNOWN] + SPAN_COLORS, sections, rects, generated.split(" ")[0])
    readme_stats = {
        "units_matched": completed_units, "units_total": len(units),
        "fn_matched": functions_matched, "fn_total": functions_total,
        "code_matched": game_matched, "code_total": game_total,
        "fn_named": naming["named"], "fn_nameable": naming["total"],
        "data_done": data["done"], "data_total": data["total"], "data_kept_out": data["kept_out"],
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