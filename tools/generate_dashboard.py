#!/usr/bin/env python3
"""Generate the Phase 2 dashboard from the current build report and splits."""
import datetime
import hashlib
import html
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build/GJXP51/report.json"
SPLITS = ROOT / "config/GJXP51/splits.txt"
DOL = ROOT / "build/GJXP51/main.dol"
SHA_FILE = ROOT / "config/GJXP51/build.sha1"
CONFIGURE = ROOT / "configure.py"
OUTPUT = ROOT / "analysis-notes/decomp_progress_dashboard.html"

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
    (10, 0x800035AC, 0x8000D37C, "Platform boot, DVD, memory card and video"),
]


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
            entries.append((name.removesuffix(".cpp"), int(match[1], 16), int(match[2], 16)))
    return entries


def read_report():
    if not REPORT.is_file():
        raise SystemExit("Missing build/GJXP51/report.json; run ninja build/GJXP51/report.json first")
    return json.loads(REPORT.read_text(encoding="utf-8"))


def read_configured_statuses():
    statuses = {}
    pattern = re.compile(r'Object\((Matching|NonMatching), "game/([^\"]+)"\)')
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


def dol_status():
    if not DOL.is_file() or not SHA_FILE.is_file():
        return "Unavailable at generation time"
    expected = SHA_FILE.read_text(encoding="utf-8").split()[0].lower()
    actual = hashlib.sha1(DOL.read_bytes()).hexdigest()
    return ("OK" if actual == expected else "MISMATCH") + " at generation time (" + actual + ")"


def timestamp(path):
    return datetime.datetime.fromtimestamp(path.stat().st_mtime, datetime.timezone.utc).strftime("%Y-%m-%d %H:%M UTC")


def main():
    report = read_report()
    statuses = read_configured_statuses()
    totals = report.get("measures", {})
    game = next((c.get("measures", {}) for c in report.get("categories", []) if c.get("id") == "game"), {})
    spans = build_spans(report)
    unit_rows = []
    units = [u for u in report.get("units", []) if "game" in u.get("metadata", {}).get("progress_categories", []) and not u.get("metadata", {}).get("auto_generated", False)]
    for unit in units:
        meta, measures = unit.get("metadata", {}), unit.get("measures", {})
        name = unit.get("name", "").removeprefix("main/game/")
        size = integer(measures, "total_code")
        matched = integer(measures, "matched_code")
        fuzzy = float(measures.get("fuzzy_match_percent", 0.0))
        source = meta.get("source_path", "")
        status = statuses.get(source.removeprefix("src/"), "NonMatching")
        source_cell = '<a href="{}">{}</a>'.format(esc("../" + source), esc(source)) if source else "—"
        unit_rows.append('<tr data-search="{}" data-status="{}" data-size="{}" data-matched="{}">'
                         '<td>{}</td><td>{}</td><td>{:,}</td><td>{:,}</td><td>{:.2f}%</td><td>{}</td></tr>'.format(
                             esc((name + " " + source).lower()), esc(status), size, matched,
                             esc(name), esc(status), size, matched, fuzzy, source_cell))
    span_rows = []
    colors = ["#e85d75", "#ef9651", "#e2ad42", "#4b83df", "#9669da",
              "#dc6fa1", "#37a69a", "#39a5c2", "#7474d8", "#24a580"]
    for span in spans:
        bar = max(0.0, min(100.0, span["percent"]))
        color = colors[span["number"] - 1]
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
    total = integer(totals, "total_code")
    matched = integer(totals, "matched_code")
    complete = integer(totals, "complete_code")
    completed_units = sum(1 for unit in units
                          if statuses.get(unit.get("metadata", {}).get("source_path", "").removeprefix("src/")) == "Matching")
    generated = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
    content = '''<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Vexx decompilation status</title><style>
:root{{color-scheme:light;--bg:#f5f7fc;--surface:#fff;--text:#1b2435;--muted:#607087;--border:#dbe2ed;--accent:#3469bc;--accent-soft:#eaf1ff;--shadow:0 3px 14px #2538580c;--bar:#e7edf5;--warning:#fff7e5;--warning-border:#e7bd5e;font-family:Inter,ui-sans-serif,system-ui,-apple-system,'Segoe UI',sans-serif}}
:root[data-theme="dark"]{{color-scheme:dark;--bg:#10151f;--surface:#192130;--text:#e9edf6;--muted:#a7b5c9;--border:#334054;--accent:#9bc0ff;--accent-soft:#263b5d;--shadow:0 4px 18px #0003;--bar:#303b4c;--warning:#342b1b;--warning-border:#ad8340}}
*{{box-sizing:border-box}}html{{scroll-behavior:smooth}}body{{margin:0;background:var(--bg);color:var(--text);line-height:1.55}}a{{color:var(--accent)}}a:hover{{text-decoration-thickness:2px}}button,input,select{{font:inherit}}button,input,select{{border:1px solid var(--border);border-radius:.7rem;background:var(--surface);color:var(--text);min-height:44px}}button{{cursor:pointer}}:focus-visible{{outline:3px solid var(--accent);outline-offset:3px}}
.shell{{max-width:1480px;margin:auto;padding:0 2rem 4rem}}.topbar{{padding:2rem 0 1.4rem;display:flex;justify-content:space-between;gap:1rem;align-items:flex-start}}.brand{{display:flex;gap:1rem;align-items:center}}.brand-mark{{width:46px;height:46px;display:grid;place-items:center;border-radius:15px;background:var(--accent);color:var(--surface);font-weight:850;font-size:1.35rem}}h1{{font-size:1.7rem;line-height:1.2;margin:0;letter-spacing:-.035em}}.subtitle{{margin:.25rem 0 0;color:var(--muted);font-size:.9rem}}.theme-toggle{{padding:.55rem 1rem;white-space:nowrap}}.nav{{display:flex;gap:.45rem;overflow-x:auto;padding:.7rem 0;border-block:1px solid var(--border)}}.nav a{{white-space:nowrap;padding:.6rem 1rem;border-radius:999px;text-decoration:none;color:var(--muted);font-size:.88rem;font-weight:650}}.nav a:first-child,.nav a:hover{{background:var(--accent-soft);color:var(--accent)}}
section{{margin:2rem 0;scroll-margin-top:1rem}}.section-heading{{display:flex;align-items:baseline;justify-content:space-between;gap:1rem;flex-wrap:wrap;margin-bottom:.35rem}}h2{{font-size:1.25rem;letter-spacing:-.025em;margin:0}}.section-copy{{max-width:82rem;color:var(--muted);font-size:.87rem;margin:.45rem 0 1.2rem}}.eyebrow{{font-size:.72rem;letter-spacing:.09em;text-transform:uppercase;color:var(--muted);font-weight:750}}.notice{{border:1px solid var(--warning-border);border-radius:1rem;padding:1rem 1.2rem;background:var(--warning);font-size:.9rem;margin:1.5rem 0}}.notice strong{{color:var(--text)}}
.cards{{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:1rem}}.card,.span-card,.panel{{background:var(--surface);border:1px solid var(--border);border-radius:1.15rem;box-shadow:var(--shadow)}}.card{{padding:1.2rem;min-width:0}}.card-label{{font-size:.72rem;letter-spacing:.07em;text-transform:uppercase;color:var(--muted);font-weight:750}}strong.metric{{display:block;font-size:1.25rem;line-height:1.35;letter-spacing:-.025em;margin:.55rem 0;overflow-wrap:anywhere}}.card:nth-child(2) strong{{color:var(--accent)}}.card:nth-child(4) strong{{color:#21866c}}.card-note{{color:var(--muted);font-size:.76rem}}
.span-grid{{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:1rem}}.span-card{{padding:1.2rem;min-width:0;border-top:3px solid var(--span-color)}}.span-heading{{display:flex;justify-content:space-between;align-items:center;gap:1rem}}.span-tag{{font-size:.7rem;letter-spacing:.08em;font-weight:800;color:var(--span-color)}}.span-score{{font-weight:800;font-size:1.1rem}}.span-score small{{font-size:.7rem;color:var(--muted);font-weight:600}}.span-card h3{{margin:.65rem 0 .2rem;font-size:1rem;line-height:1.35}}code{{font-family:ui-monospace,SFMono-Regular,Consolas,monospace;font-size:.78rem;overflow-wrap:anywhere}}.span-card code{{color:var(--muted)}}.bar{{height:.45rem;background:var(--bar);border-radius:1rem;margin:1rem 0;overflow:hidden}}.bar span{{display:block;height:100%;background:var(--span-color);border-radius:inherit}}.span-metrics{{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:.75rem 1rem}}.span-metrics div{{display:flex;flex-direction:column;gap:.15rem;min-width:0}}.span-metrics span{{font-size:.72rem;color:var(--muted)}}.span-metrics strong{{font-size:.83rem;font-variant-numeric:tabular-nums}}
.panel{{padding:1.2rem}}.filters{{display:flex;gap:.75rem;flex-wrap:wrap;align-items:end}}.filters label{{display:flex;flex-direction:column;gap:.3rem;font-size:.75rem;color:var(--muted);font-weight:700}}input,select{{padding:.55rem .8rem}}input[type=search]{{min-width:18rem}}#count{{font-size:.8rem;color:var(--muted)}}.table-wrap{{overflow-x:auto}}table{{border-collapse:collapse;width:100%;font-size:.83rem}}th,td{{padding:.75rem .7rem;border-bottom:1px solid var(--border);text-align:left;vertical-align:top}}th{{color:var(--muted);font-size:.7rem;text-transform:uppercase;letter-spacing:.05em;white-space:nowrap}}tbody tr:hover{{background:var(--accent-soft)}}td:nth-child(2){{font-weight:650}}.evidence-list{{display:flex;gap:.75rem;flex-wrap:wrap;padding:0;list-style:none}}.evidence-list a{{display:block;padding:.6rem .85rem;background:var(--accent-soft);border-radius:.65rem;text-decoration:none;font-size:.86rem;font-weight:600}}.muted{{color:var(--muted)}}
@media(max-width:1000px){{.cards{{grid-template-columns:repeat(2,minmax(0,1fr))}}}}@media(max-width:650px){{.shell{{padding:0 1rem 3rem}}.topbar{{padding-top:1.25rem}}.brand-mark{{width:40px;height:40px}}h1{{font-size:1.35rem}}.cards,.span-grid{{grid-template-columns:1fr}}.filters label,input[type=search],select{{width:100%;min-width:0}}.theme-toggle{{font-size:.8rem}}}}@media(prefers-reduced-motion:reduce){{html{{scroll-behavior:auto}}}}
</style></head><body><div class="shell"><header class="topbar"><div class="brand"><div class="brand-mark" aria-hidden="true">V</div><div><h1>Vexx decompilation</h1><p class="subtitle">GameCube GJXP51 · Phase 2 progress</p></div></div><button class="theme-toggle" id="theme-toggle" type="button" aria-label="Toggle color theme">Dark theme</button></header>
<nav class="nav" aria-label="Dashboard sections"><a href="#overview">Overview</a><a href="#spans">Memory spans</a><a href="#source-units">Game units</a><a href="#evidence">Evidence</a></nav>
<main><section id="overview"><div class="section-heading"><h2>Project overview</h2><span class="eyebrow">Retail build · GJXP51</span></div>
<p class="section-copy">Generated {generated}; ObjDiff report modified {report_time}. Metrics reflect that report and may be stale after source changes.</p>
<p class="notice"><strong>Phase 2:</strong> split coverage and retail fallback linking are established. Functional C++ recovery remains incomplete; placeholder markers are a lower bound on unfinished source. ObjDiff matches include NonMatching and assembly-backed units. A fuzzy score, report match, or fallback DOL hash alone does not establish a byte-exact C++ recovery.</p>
<div class="cards"><div class="card"><span class="card-label">Retail DOL SHA-1</span><strong class="metric">{dol}</strong><span class="card-note">Checked when this page was generated</span></div>
<div class="card"><span class="card-label">ObjDiff reported code</span><strong class="metric">{percentage:.2f}%</strong><span class="card-note">{matched:,} / {total:,} bytes</span></div>
<div class="card"><span class="card-label">ObjDiff complete code bytes</span><strong class="metric">{complete:,} bytes</strong><span class="card-note">Build report measure; see report timestamp</span></div>
<div class="card"><span class="card-label">Configured Matching units</span><strong class="metric">{completed_units} / {unit_count}</strong><span class="card-note">Status read from configure.py</span></div></div></section>
<section id="spans"><div class="section-heading"><h2>Memory spans</h2><span class="eyebrow">10 address regions</span></div><p class="section-copy">Ranges are start-inclusive and end-exclusive. Split bytes describe address topology. ObjDiff reported bytes use whole units inside each span; crossing units are excluded from the reported-byte measure. A unit with a placeholder marker may also contain recovered functions; absence of the marker does not prove recovery.</p>
<div class="span-grid">{span_rows}</div></section>
<section id="source-units"><div class="section-heading"><h2>Game source units</h2><span class="eyebrow">{unit_count} configured units</span></div><p class="section-copy">Matching is the configured unit status. ObjDiff matched bytes and fuzzy similarity are report measures, not independent linked-byte proof.</p><div class="panel"><div class="filters">
<label>Search <input id="search" type="search" placeholder="Name or source path"></label>
<label>Status <select id="status"><option value="">All</option><option>Matching</option><option>NonMatching</option></select></label>
<label>Sort <select id="sort"><option value="name">Name</option><option value="remaining">Most unmatched reported bytes</option><option value="size">Largest code size</option></select></label></div>
<p id="count" role="status"></p><div class="table-wrap"><table><thead><tr><th>Unit</th><th>Configuration</th><th>Code bytes</th><th>ObjDiff matched bytes</th><th>Fuzzy similarity</th><th>Source</th></tr></thead><tbody id="units">{unit_rows}</tbody></table></div></div></section>
<section id="evidence"><div class="section-heading"><h2>Evidence and verification</h2><span class="eyebrow">Research notes</span></div><ul class="evidence-list"><li><a href="phase2-cleanup-audit-2026-11-03.md">Phase 2 cleanup audit</a></li>
<li><a href="gc-dvd-gamecube-open-match-investigation.md">GAMECUBE_Open linked-byte investigation</a></li>
<li><a href="gc-dvd-init-async-load-exact-match-report.md">InitAsyncLoad linked-byte evidence</a></li>
<li><a href="../archived/README.md">Archive index</a></li></ul>
<p class="section-copy">Native tests and inline-assembly checks are not run by this dashboard. See the audit and rerun the relevant checks before making a current claim.</p></section></main></div>
<script>
const body=document.getElementById('units'), rows=Array.from(body.rows), search=document.getElementById('search'), status=document.getElementById('status'), sort=document.getElementById('sort'), count=document.getElementById('count');
function update(){{const q=search.value.toLowerCase(), mode=status.value;let n=0;rows.forEach(r=>{{r.hidden=!r.dataset.search.includes(q)||(mode&&r.dataset.status!==mode);if(!r.hidden)n++;}});count.textContent=n+' of '+rows.length+' units shown';const key=sort.value;rows.sort((a,b)=>key==='size'?Number(b.dataset.size)-Number(a.dataset.size):key==='remaining'?(Number(b.dataset.size)-Number(b.dataset.matched))-(Number(a.dataset.size)-Number(a.dataset.matched)):a.cells[0].textContent.localeCompare(b.cells[0].textContent));rows.forEach(r=>body.appendChild(r));}}
search.addEventListener('input',update);status.addEventListener('change',update);sort.addEventListener('change',update);update();
const themeButton=document.getElementById('theme-toggle');
function setTheme(theme){{document.documentElement.dataset.theme=theme;themeButton.textContent=theme==='dark'?'Light theme':'Dark theme';try{{localStorage.setItem('vexx-dashboard-theme',theme)}}catch(e){{}}}}
let savedTheme=null;try{{savedTheme=localStorage.getItem('vexx-dashboard-theme')}}catch(e){{}}setTheme(savedTheme||((window.matchMedia&&window.matchMedia('(prefers-color-scheme: dark)').matches)?'dark':'light'));
themeButton.addEventListener('click',()=>setTheme(document.documentElement.dataset.theme==='dark'?'light':'dark'));
</script></body></html>'''.format(generated=generated, report_time=timestamp(REPORT), dol=esc(dol_status()),
                              matched=matched, total=total, percentage=(100.0 * matched / total if total else 0.0),
                              complete=complete, completed_units=completed_units, unit_count=len(units),
                              span_rows="\n".join(span_rows), unit_rows="\n".join(unit_rows))
    OUTPUT.write_text(content, encoding="utf-8")
    print("Generated {} ({} reported game units)".format(OUTPUT, len(units)))
    for span in spans:
        if span["excluded_edge_bytes"] or span["missing_sources"]:
            print("Span {}: {} edge bytes excluded, {} report/source entries unavailable".format(
                span["number"], span["excluded_edge_bytes"], span["missing_sources"]))


if __name__ == "__main__":
    main()
