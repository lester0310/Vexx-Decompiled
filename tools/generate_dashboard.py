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
DATA_OUTPUT = ROOT / "analysis-notes/dashboard-data.js"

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
    pattern = re.compile(r'Object\((Matching|NonMatching),\s*"game/([^\"]+)"(?:\s*,[^)]*)?\)')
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
    except (OSError, subprocess.SubprocessError):
        return set()
    return {line[3:].strip() for line in out.splitlines() if len(line) > 3}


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
        })
    return rows


def dol_status():
    if not DOL.is_file() or not SHA_FILE.is_file():
        return "Unavailable at generation time"
    expected = SHA_FILE.read_text(encoding="utf-8").split()[0].lower()
    actual = hashlib.sha1(DOL.read_bytes()).hexdigest()
    return ("OK" if actual == expected else "MISMATCH") + " at generation time (" + actual + ")"


def timestamp(path):
    return datetime.datetime.fromtimestamp(path.stat().st_mtime, datetime.timezone.utc).strftime("%Y-%m-%d %H:%M UTC")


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
            '<button type="button" id="p-next">Next</button></div></div></section>'
            '<style>.nav a:first-child[aria-selected="false"]:not(:hover){{background:none;color:var(--muted)}}.pending-cards{{margin-top:1rem}}.filters .check{{flex-direction:row;align-items:center;gap:.5rem;min-height:44px}}'
            '.filters .check input{{min-height:auto;width:1.1rem;height:1.1rem}}.pending-table thead{{position:static}}.pending-table td,.pending-table th{{white-space:nowrap}}.pending-table td:nth-child(n+8){{white-space:normal;min-width:10rem}}.pending-table td:first-child{{white-space:normal;overflow-wrap:anywhere;min-width:12rem}}.pending-table td:nth-child(8) code{{display:block}}'
            '.pending-table .num{{text-align:right;font-variant-numeric:tabular-nums}}.pending-table td.wrap{{white-space:normal;min-width:14rem}}'
            '.state{{display:inline-block;padding:.15rem .55rem;border-radius:99px;font-size:.72rem;font-weight:700}}'
            '.state-pending{{background:var(--bar);color:var(--muted)}}.state-in-progress{{background:#e6effd;color:#2f5f9e}}'
            '.state-blocked{{background:#fbe6e6;color:#a23b3b}}.state-ready-to-promote{{background:#e2f3ea;color:#25734f}}'
            ':root[data-theme="dark"] .state-in-progress{{background:#26374f;color:#a9c7ff}}:root[data-theme="dark"] .state-blocked{{background:#4a2627;color:#f2b3b3}}'
            ':root[data-theme="dark"] .state-ready-to-promote{{background:#1f3d30;color:#9fdcbc}}'
            '.tag{{display:inline-block;margin-left:.35rem;padding:.05rem .4rem;border-radius:.35rem;font-size:.66rem;font-weight:700;background:var(--accent-soft);color:var(--accent)}}'
            '.sim{{display:flex;align-items:center;gap:.5rem}}.sim .bar{{width:3.5rem;margin:0;height:.4rem;--span-color:var(--accent)}}'
            '.sim b{{font-variant-numeric:tabular-nums;font-weight:650;min-width:3.6rem}}.fn small{{color:var(--muted)}}</style>'
            ).format(total=total, stubs=stubs, cards=card_html, spans=span_options)


PENDING_SCRIPT = r"""
(function(){
const data=window.DASHBOARD_PENDING||[];const $=id=>document.getElementById(id);
const body=$('p-rows'),search=$('p-search'),state=$('p-state'),band=$('p-band'),span=$('p-span'),sort=$('p-sort'),stubs=$('p-stubs'),count=$('p-count'),prev=$('p-prev'),next=$('p-next'),label=$('p-page');
const kb=n=>n>=1048576?(n/1048576).toFixed(2)+' MB':n>=1024?(n/1024).toFixed(1)+' KB':n+' B';
function cell(tr,content,cls){const td=document.createElement('td');if(cls)td.className=cls;if(content instanceof Node)td.appendChild(content);else td.textContent=content;tr.appendChild(td);return td}
function el(tag,cls,text){const e=document.createElement(tag);if(cls)e.className=cls;if(text!=null)e.textContent=text;return e}
const rows=data.map(u=>{const tr=document.createElement('tr');
 const name=el('span');if(u.source){const a=el('a',null,u.name);a.href='../'+u.source;name.appendChild(a)}else name.textContent=u.name;
 if(u.edited)name.appendChild(el('span','tag','edited'));if(u.stub)name.appendChild(el('span','tag','stub'));cell(tr,name);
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


def main():
    report = read_report()
    statuses = read_configured_statuses()
    totals = report.get("measures", {})
    game = next((c.get("measures", {}) for c in report.get("categories", []) if c.get("id") == "game"), {})
    game_total = integer(game, "total_code")
    game_matched = integer(game, "matched_code")
    spans = build_spans(report)
    units = [u for u in report.get("units", []) if "game" in u.get("metadata", {}).get("progress_categories", []) and not u.get("metadata", {}).get("auto_generated", False)]
    unit_data = []
    for unit in units:
        meta, measures = unit.get("metadata", {}), unit.get("measures", {})
        name = unit.get("name", "").removeprefix("main/game/")
        size = integer(measures, "total_code")
        matched = integer(measures, "matched_code")
        fuzzy = float(measures["fuzzy_match_percent"]) if measures.get("fuzzy_match_percent") is not None else None
        source = meta.get("source_path", "")
        status = statuses.get(source.removeprefix("src/"), "NonMatching")
        unit_data.append({"name": name, "source": source, "status": status,
                          "size": size, "matched": matched, "fuzzy": fuzzy})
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
    partial_nonmatching = sum(1 for item in unit_data
                              if item["status"] == "NonMatching" and item["matched"] > 0)
    unstarted_nonmatching = sum(1 for item in unit_data
                                if item["status"] == "NonMatching" and item["matched"] == 0)
    configured_nonmatching = len(units) - completed_units
    matching_pct = 100 * completed_units / len(units) if units else 0
    partial_pct = 100 * partial_nonmatching / len(units) if units else 0
    pending = [item for item in unit_data if item["status"] != "Matching"]
    bands = [sum(1 for u in pending if u["fuzzy"] is not None and u["fuzzy"] < 80),
             sum(1 for u in pending if u["fuzzy"] is not None and 80 <= u["fuzzy"] < 90),
             sum(1 for u in pending if u["fuzzy"] is not None and 90 <= u["fuzzy"] < 100),
             sum(1 for u in pending if u["fuzzy"] is not None and u["fuzzy"] >= 100),
             sum(1 for u in pending if u["fuzzy"] is None)]
    band_labels = ["Below 80% similarity", "80–89.99% similarity", "90–99.99% similarity", "100% similarity, NonMatching", "Similarity unavailable"]
    band_colors = ["#aeb8c7", "#d49b37", "#7f9dd8", "#866cbd", "#6f7785"]
    all_bands = [(completed_units, "Configured Matching", "#43856f")] + list(zip(bands, band_labels, band_colors))
    status_segments = "".join('<span style="background:{};width:{}%"></span>'.format(color, count * 100 / len(units) if units else 0) for count, label, color in all_bands)
    status_legend = "".join('<span><i class="dot" style="background:{}"></i><b>{}</b> {}</span>'.format(color, count, esc(label)) for count, label, color in all_bands)
    status_description = ", ".join(str(count) + " " + label for count, label, color in all_bands)
    generated = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M UTC")
    content = '''<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Vexx decompilation status</title><style>
:root{{color-scheme:light;--bg:#f5f7fc;--surface:#fff;--text:#1b2435;--muted:#607087;--border:#dbe2ed;--accent:#3469bc;--accent-soft:#eaf1ff;--shadow:0 3px 14px #2538580c;--bar:#e7edf5;--warning:#fff7e5;--warning-border:#e7bd5e;font-family:Inter,ui-sans-serif,system-ui,-apple-system,'Segoe UI',sans-serif}}
:root[data-theme="dark"]{{color-scheme:dark;--bg:#10151f;--surface:#192130;--text:#e9edf6;--muted:#a7b5c9;--border:#334054;--accent:#9bc0ff;--accent-soft:#263b5d;--shadow:0 4px 18px #0003;--bar:#303b4c;--warning:#342b1b;--warning-border:#ad8340}}
*{{box-sizing:border-box}}html{{scroll-behavior:smooth}}body{{margin:0;background:var(--bg);color:var(--text);line-height:1.55}}a{{color:var(--accent)}}a:hover{{text-decoration-thickness:2px}}button,input,select{{font:inherit}}button,input,select{{border:1px solid var(--border);border-radius:.7rem;background:var(--surface);color:var(--text);min-height:44px}}button{{cursor:pointer}}:focus-visible{{outline:3px solid var(--accent);outline-offset:3px}}
.shell{{max-width:1480px;margin:auto;padding:0 2rem 4rem}}.topbar{{padding:2rem 0 1.4rem;display:flex;justify-content:space-between;gap:1rem;align-items:flex-start}}.brand{{display:flex;gap:1rem;align-items:center}}.brand-mark{{width:46px;height:46px;display:grid;place-items:center;border-radius:15px;background:var(--accent);color:var(--surface);font-weight:850;font-size:1.35rem}}h1{{font-size:1.7rem;line-height:1.2;margin:0;letter-spacing:-.035em}}.subtitle{{margin:.55rem 0 0;color:var(--muted);font-size:.9rem}}.theme-toggle{{padding:.55rem 1rem;white-space:nowrap}}.nav{{display:flex;gap:.45rem;overflow-x:auto;padding:.7rem 0;border-block:1px solid var(--border)}}.nav a{{white-space:nowrap;padding:.6rem 1rem;border-radius:999px;text-decoration:none;color:var(--muted);font-size:.88rem;font-weight:650}}.nav a:first-child,.nav a:hover{{background:var(--accent-soft);color:var(--accent)}}
section{{margin:2rem 0;scroll-margin-top:1rem}}.section-heading{{display:flex;align-items:baseline;justify-content:space-between;gap:1rem;flex-wrap:wrap;margin-bottom:.35rem}}h2{{font-size:1.25rem;letter-spacing:-.025em;margin:0}}.section-copy{{max-width:82rem;color:var(--muted);font-size:.87rem;margin:.45rem 0 1.2rem}}.eyebrow{{font-size:.72rem;letter-spacing:.09em;text-transform:uppercase;color:var(--muted);font-weight:750}}.notice{{border:1px solid var(--warning-border);border-radius:1rem;padding:1rem 1.2rem;background:var(--warning);font-size:.9rem;margin:1.5rem 0}}.notice strong{{color:var(--text)}}
.cards{{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:1rem}}.card,.span-card,.panel{{background:var(--surface);border:1px solid var(--border);border-radius:1.15rem;box-shadow:var(--shadow)}}.card{{padding:1.2rem;min-width:0}}.card-label{{font-size:.72rem;letter-spacing:.07em;text-transform:uppercase;color:var(--muted);font-weight:750}}strong.metric{{display:block;font-size:1.25rem;line-height:1.35;letter-spacing:-.025em;margin:.55rem 0;overflow-wrap:anywhere}}.card:nth-child(2) strong{{color:var(--accent)}}.card:nth-child(4) strong{{color:#21866c}}.card-note{{color:var(--muted);font-size:.76rem}}
.span-grid{{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:1rem}}.span-card{{padding:1.2rem;min-width:0;border-top:3px solid var(--span-color)}}.span-heading{{display:flex;justify-content:space-between;align-items:center;gap:1rem}}.span-tag{{font-size:.7rem;letter-spacing:.08em;font-weight:800;color:var(--span-color)}}.span-score{{font-weight:800;font-size:1.1rem}}.span-score small{{font-size:.7rem;color:var(--muted);font-weight:600}}.span-card h3{{margin:.65rem 0 .2rem;font-size:1rem;line-height:1.35}}code{{font-family:ui-monospace,SFMono-Regular,Consolas,monospace;font-size:.78rem;overflow-wrap:anywhere}}.span-card code{{color:var(--muted)}}.bar{{height:.45rem;background:var(--bar);border-radius:1rem;margin:1rem 0;overflow:hidden}}.bar span{{display:block;height:100%;background:var(--span-color);border-radius:inherit}}.span-metrics{{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:.75rem 1rem}}.span-metrics div{{display:flex;flex-direction:column;gap:.15rem;min-width:0}}.span-metrics span{{font-size:.72rem;color:var(--muted)}}.span-metrics strong{{font-size:.83rem;font-variant-numeric:tabular-nums}}
.panel{{padding:1.2rem}}.filters{{display:flex;gap:.75rem;flex-wrap:wrap;align-items:end}}.filters label{{display:flex;flex-direction:column;gap:.3rem;font-size:.75rem;color:var(--muted);font-weight:700}}input,select{{padding:.55rem .8rem}}input[type=search]{{min-width:18rem}}#count{{font-size:.8rem;color:var(--muted)}}.table-wrap{{overflow-x:auto}}table{{border-collapse:collapse;width:100%;font-size:.83rem}}th,td{{padding:.75rem .7rem;border-bottom:1px solid var(--border);text-align:left;vertical-align:top}}th{{color:var(--muted);font-size:.7rem;text-transform:uppercase;letter-spacing:.05em;white-space:nowrap}}tbody tr:hover{{background:var(--accent-soft)}}td:nth-child(2){{font-weight:650}}.evidence-list{{display:flex;gap:.75rem;flex-wrap:wrap;padding:0;list-style:none}}.evidence-list a{{display:block;padding:.6rem .85rem;background:var(--accent-soft);border-radius:.65rem;text-decoration:none;font-size:.86rem;font-weight:600}}.muted{{color:var(--muted)}}
@media(max-width:1000px){{.cards{{grid-template-columns:repeat(2,minmax(0,1fr))}}}}@media(max-width:650px){{.shell{{padding:0 1rem 3rem}}.topbar{{padding-top:1.25rem}}.brand-mark{{width:40px;height:40px}}h1{{font-size:1.35rem}}.cards,.span-grid{{grid-template-columns:1fr}}.filters label,input[type=search],select{{width:100%;min-width:0}}.theme-toggle{{font-size:.8rem}}}}@media(prefers-reduced-motion:reduce){{html{{scroll-behavior:auto}}}}
/* Material-inspired dashboard hierarchy */
:root{{--bg:#f4f6fb;--surface:#fff;--text:#191c22;--muted:#555f70;--border:#dfe3eb;--accent:#345f9c;--accent-soft:#e7efff;--shadow:0 1px 3px #172b4d0b,0 5px 18px #172b4d0a;--bar:#e5e9f0}}
:root[data-theme="dark"]{{--bg:#111318;--surface:#1b1e24;--text:#e3e2e9;--muted:#c1c6d1;--border:#343943;--accent:#a9c7ff;--accent-soft:#28364d;--shadow:0 2px 10px #0003;--bar:#353943}}
body{{font-family:Roboto,'Segoe UI',system-ui,sans-serif;line-height:1.55}}.shell{{max-width:1360px;padding-inline:clamp(1rem,4vw,3.5rem)}}
.topbar{{padding:1.8rem 0 1.1rem;align-items:center}}.brand-mark{{border-radius:14px;background:linear-gradient(145deg,#4779bd,#294c80);box-shadow:0 5px 14px #345f9c35}}h1{{font-size:1.8rem;letter-spacing:-.04em;font-weight:650}}.subtitle{{font-size:.92rem}}
.nav{{position:sticky;top:0;z-index:5;background:color-mix(in srgb,var(--bg) 92%,transparent);backdrop-filter:blur(12px);border:0;border-bottom:1px solid var(--border);padding:.65rem 0}}.nav a{{padding:.55rem 1rem}}.nav a[aria-selected="true"]{{background:var(--accent);color:var(--bg)}}[hidden]{{display:none!important}}.pager{{display:flex;align-items:center;gap:.8rem;margin-top:1rem;flex-wrap:wrap}}.pager button{{padding:.4rem 1rem}}.pager button:disabled{{opacity:.45;cursor:default}}
section{{margin:2.4rem 0}}h2{{font-size:1.35rem;font-weight:650;letter-spacing:-.025em}}.eyebrow{{letter-spacing:.04em;background:var(--accent-soft);padding:.35rem .7rem;border-radius:99px;color:var(--accent)}}
.notice{{border:0;border-left:4px solid #d59e36;background:var(--warning);border-radius:.4rem 1rem 1rem .4rem;padding:1rem 1.2rem}}
.cards{{grid-template-columns:repeat(3,minmax(0,1fr));gap:.9rem}}.card{{position:relative;padding:1.15rem 1.25rem;border-radius:1rem;box-shadow:var(--shadow);transition:transform .16s,box-shadow .16s}}.card:hover{{transform:translateY(-2px);box-shadow:0 7px 22px #172b4d16}}.card-label{{letter-spacing:.045em}}strong.metric{{font-size:1.55rem;letter-spacing:-.04em;font-variant-numeric:tabular-nums}}.card:first-child{{border-top:3px solid var(--accent)}}.card:nth-child(2){{border-top:3px solid #478a75}}.card:nth-child(3){{border-top:3px solid #7184a4}}
.status-overview{{margin-top:1rem;padding:1.1rem 1.25rem;background:var(--surface);border:1px solid var(--border);border-radius:1rem;box-shadow:var(--shadow)}}.status-title{{font-size:.82rem;font-weight:700;margin-bottom:.65rem}}.status-track{{display:flex;height:12px;overflow:hidden;border-radius:99px;background:var(--bar)}}.status-track span{{display:block;height:100%}}.status-match{{background:#43856f}}.status-partial{{background:#d49b37}}.status-open{{background:#b7beca}}.status-legend{{display:flex;flex-wrap:wrap;gap:.55rem 1.3rem;margin-top:.7rem;color:var(--muted);font-size:.78rem}}.status-legend b{{color:var(--text)}}.dot{{display:inline-block;width:8px;height:8px;border-radius:50%;margin-right:.4rem}}
.span-grid{{gap:1rem}}.span-card,.panel{{border-radius:1rem;box-shadow:var(--shadow)}}.span-card{{padding:1.25rem;border-top:0;border-left:3px solid var(--span-color)}}.span-tag{{padding:.25rem .55rem;border-radius:99px;background:color-mix(in srgb,var(--span-color) 13%,var(--surface))}}.bar{{height:.55rem}}.panel{{padding:1.2rem 1.3rem}}.filters{{gap:1rem;padding-bottom:.6rem}}.filters label{{gap:.4rem}}input[type=search]{{min-width:min(25rem,45vw)}}input,select{{border-radius:.65rem;padding-inline:.9rem}}table{{font-size:.84rem}}thead{{position:sticky;top:54px;z-index:2;background:var(--surface)}}th{{padding-block:.9rem;border-bottom:2px solid var(--border)}}td{{padding-block:.82rem}}tbody tr:nth-child(even){{background:color-mix(in srgb,var(--surface) 92%,var(--bg))}}tbody tr:hover{{background:var(--accent-soft)}}td:nth-child(1){{font-weight:650}}td:nth-child(2){{white-space:nowrap}}.evidence-list a{{border-radius:99px;padding:.65rem 1rem}}
@media(max-width:900px){{.cards{{grid-template-columns:repeat(2,minmax(0,1fr))}}}}@media(max-width:600px){{.cards{{grid-template-columns:1fr}}.topbar{{align-items:flex-start}}h1{{font-size:1.45rem}}.nav a{{padding:.5rem .75rem}}.filters{{display:grid;grid-template-columns:1fr}}input[type=search]{{min-width:0}}.status-legend{{display:grid;grid-template-columns:1fr 1fr}}}}
.phase-roadmap{{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:.8rem;margin:1.35rem 0 1.6rem}}.phase-card{{position:relative;padding:1rem 1rem 1rem 1.15rem;background:var(--surface);border:1px solid var(--border);border-radius:.9rem;box-shadow:var(--shadow)}}.phase-card:before{{content:"";position:absolute;left:0;top:.8rem;bottom:.8rem;width:3px;background:var(--border);border-radius:0 4px 4px 0}}.phase-card.done:before{{background:#43856f}}.phase-card.current{{background:var(--accent-soft);border:2px solid var(--accent);padding:.94rem 1.05rem}}.phase-card.current:before{{background:var(--accent)}}.phase-step{{display:flex;justify-content:space-between;gap:.5rem;margin-bottom:.45rem}}.phase-index{{font-size:.68rem;font-weight:800;letter-spacing:.08em;color:var(--muted);text-transform:uppercase}}.phase-state{{font-size:.65rem;font-weight:750;border-radius:99px;padding:.2rem .5rem;background:var(--bg);color:var(--muted);white-space:nowrap}}.phase-card.done .phase-state{{color:#26745e;background:#e4f3ec}}.phase-card.current .phase-state{{color:var(--accent);background:var(--surface)}}.phase-card h3{{font-size:.92rem;margin:.1rem 0 .35rem;line-height:1.3}}.phase-card p{{font-size:.76rem;color:var(--muted);line-height:1.45;margin:0}}@media(max-width:900px){{.phase-roadmap{{grid-template-columns:repeat(2,minmax(0,1fr))}}}}@media(max-width:600px){{.phase-roadmap{{grid-template-columns:1fr;gap:.6rem}}}}
</style></head><body><div class="shell"><header class="topbar"><div class="brand"><div class="brand-mark" aria-hidden="true">V</div><div><h1>Vexx decompilation</h1><p class="subtitle"><span class="eyebrow">Retail build · GJXP51</span></p></div></div><button class="theme-toggle" id="theme-toggle" type="button" aria-label="Toggle color theme">Dark theme</button></header>
<nav class="nav" role="tablist" aria-label="Dashboard sections"><a id="tab-overview" role="tab" aria-controls="overview" aria-selected="true" href="#overview">Overview</a><a id="tab-spans" role="tab" aria-controls="spans" aria-selected="false" tabindex="-1" href="#spans">Memory spans</a><a id="tab-source-units" role="tab" aria-controls="source-units" aria-selected="false" tabindex="-1" href="#source-units">Game units</a><a id="tab-pending" role="tab" aria-controls="pending" aria-selected="false" tabindex="-1" href="#pending">Pending units</a><a id="tab-evidence" role="tab" aria-controls="evidence" aria-selected="false" tabindex="-1" href="#evidence">Evidence</a></nav>
<main><section id="overview">
<div class="phase-roadmap" aria-label="Project phases">
<article class="phase-card done"><div class="phase-step"><span class="phase-index">Phase 1</span><span class="phase-state">Established</span></div><h3>Foundation &amp; coverage</h3><p>Target build, split map, and retail fallback are in place for GJXP51.</p></article>
<article class="phase-card current" aria-current="step"><div class="phase-step"><span class="phase-index">Phase 2</span><span class="phase-state">Current phase</span></div><h3>Recover source code</h3><p>Reconstruct readable C++98 per unit and match retail instructions under the no-new-assembly rule.</p></article>
<article class="phase-card"><div class="phase-step"><span class="phase-index">Phase 3</span><span class="phase-state">Next focus</span></div><h3>Verify &amp; promote</h3><p>Apply exact-match, clean-source, linked-DOL, and regression gates before promoting units.</p></article>
<article class="phase-card"><div class="phase-step"><span class="phase-index">Phase 4</span><span class="phase-state">End goal</span></div><h3>Complete the decompilation</h3><p>Replace remaining fallback behavior and reach full byte-for-byte project coverage.</p></article>
</div>
<div class="status-overview"><div class="status-title">Configured units by status and ObjDiff similarity</div><div class="status-track" role="img" aria-label="{status_description}">{status_segments}</div><div class="status-legend">{status_legend}</div><p class="section-copy">Similarity bands apply to NonMatching units and use the last ObjDiff report. Similarity is not an exact-byte match or proof of recovered behavior. Unit counts change when files are split; regenerate the report to include recent work.</p></div>
<div class="cards"><div class="card"><span class="card-label">Game code exact-match measure</span><strong class="metric">{game_percentage:.2f}%</strong><span class="card-note">{game_matched:,} / {game_total:,} ObjDiff reported bytes</span></div>
<div class="card"><span class="card-label">Game functions matched</span><strong class="metric">{game_functions:,} / {game_total_functions:,}</strong><span class="card-note">Build report function counts</span></div>
<div class="card"><span class="card-label">Configured Matching units</span><strong class="metric">{completed_units} / {unit_count}</strong><span class="card-note">Configuration status from configure.py</span></div>
<div class="card"><span class="card-label">NonMatching with report matches</span><strong class="metric">{partial_nonmatching}</strong><span class="card-note">Potential function-level review candidates; units remain NonMatching</span></div>
<div class="card"><span class="card-label">NonMatching with zero report matches</span><strong class="metric">{unstarted_nonmatching}</strong><span class="card-note">Prioritize by subsystem and tractability</span></div>
<div class="card"><span class="card-label">Retail DOL verification</span><strong class="metric">{dol_short}</strong><span class="card-note">{dol}</span></div></div>

</section>
<section id="spans"><div class="section-heading"><h2>Memory spans</h2><span class="eyebrow">10 address regions</span></div><p class="section-copy">Ranges are start-inclusive and end-exclusive. Split bytes describe address topology. ObjDiff reported bytes use whole units inside each span; crossing units are excluded from the reported-byte measure. A unit with a placeholder marker may also contain recovered functions; absence of the marker does not prove recovery.</p>
<div class="span-grid">{span_rows}</div></section>
<section id="source-units"><div class="section-heading"><h2>Game source units</h2><span class="eyebrow">{unit_count} configured units</span></div><p class="section-copy">Matching is the configured unit status. ObjDiff matched bytes and fuzzy similarity are report measures, not independent linked-byte proof.</p><div class="panel"><div class="filters">
<label>Search <input id="search" type="search" placeholder="Name or source path"></label>
<label>Status <select id="status"><option value="">All</option><option>Matching</option><option>NonMatching</option></select></label>
<label>Sort <select id="sort"><option value="name">Name</option><option value="remaining">Most unmatched reported bytes</option><option value="size">Largest code size</option></select></label></div>
<p id="count" role="status"></p><div class="table-wrap"><table><thead><tr><th>Unit</th><th>Configuration</th><th>Code bytes</th><th>ObjDiff matched bytes</th><th>Fuzzy similarity</th><th>Source</th></tr></thead><tbody id="units"></tbody></table></div><div class="pager"><button type="button" id="previous-page">Previous</button><span id="page-label" aria-live="polite"></span><button type="button" id="next-page">Next</button></div></div></section>
<!--PENDING-SECTION-->
<section id="evidence"><div class="section-heading"><h2>Evidence and verification</h2><span class="eyebrow">Research notes</span></div><ul class="evidence-list"><li><a href="sessions/2026-11-03-phase2-cleanup-audit.md">Phase 2 cleanup audit</a></li>
<li><a href="sessions/gc-dvd-gamecube-open-match-investigation.md">GAMECUBE_Open linked-byte investigation</a></li>
<li><a href="sessions/gc-dvd-init-async-load-exact-match-report.md">InitAsyncLoad linked-byte evidence</a></li>
<li><a href="../archived/README.md">Archive index</a></li></ul>
<p class="section-copy">Native tests and inline-assembly checks are not run by this dashboard. See the audit and rerun the relevant checks before making a current claim.</p></section></main></div>
<script>
const body=document.getElementById('units'), search=document.getElementById('search'), status=document.getElementById('status'), sort=document.getElementById('sort'), count=document.getElementById('count');
const rows=(window.DASHBOARD_UNITS||[]).map(u=>{{const tr=document.createElement('tr');tr.dataset.search=(u.name+' '+u.source).toLowerCase();tr.dataset.status=u.status;tr.dataset.size=u.size;tr.dataset.matched=u.matched;[u.name,u.status,u.size.toLocaleString(),u.matched.toLocaleString(),u.fuzzy == null ? 'Unavailable' : u.fuzzy.toFixed(2)+'%'].forEach(v=>{{const td=document.createElement('td');td.textContent=v;tr.appendChild(td)}});const td=document.createElement('td');if(u.source){{const a=document.createElement('a');a.href='../'+u.source;a.textContent=u.source;td.appendChild(a)}}else td.textContent='—';tr.appendChild(td);return tr}});rows.forEach(r=>body.appendChild(r));
let page=0;const pageSize=25,previous=document.getElementById('previous-page'),next=document.getElementById('next-page'),pageLabel=document.getElementById('page-label');
function update(){{const q=search.value.toLowerCase(), mode=status.value;const filtered=rows.filter(r=>r.dataset.search.includes(q)&&(!mode||r.dataset.status===mode));const key=sort.value;filtered.sort((a,b)=>key==='size'?Number(b.dataset.size)-Number(a.dataset.size):key==='remaining'?(Number(b.dataset.size)-Number(b.dataset.matched))-(Number(a.dataset.size)-Number(a.dataset.matched)):a.cells[0].textContent.localeCompare(b.cells[0].textContent));const pages=Math.max(1,Math.ceil(filtered.length/pageSize));page=Math.min(page,pages-1);body.replaceChildren(...filtered.slice(page*pageSize,(page+1)*pageSize));count.textContent=filtered.length+' of '+rows.length+' units match';pageLabel.textContent='Page '+(page+1)+' of '+pages;previous.disabled=page===0;next.disabled=page>=pages-1;}}
function resetPage(){{page=0;update()}}search.addEventListener('input',resetPage);status.addEventListener('change',resetPage);sort.addEventListener('change',resetPage);previous.addEventListener('click',()=>{{page--;update()}});next.addEventListener('click',()=>{{page++;update()}});update();
const tabs=Array.from(document.querySelectorAll('[role="tab"]'));
function selectTab(id){{const chosen=tabs.find(t=>t.getAttribute('aria-controls')===id)||tabs[0];tabs.forEach(t=>{{const selected=t===chosen;t.setAttribute('aria-selected',String(selected));t.tabIndex=selected?0:-1;const panel=document.getElementById(t.getAttribute('aria-controls'));panel.hidden=!selected;panel.setAttribute('role','tabpanel');panel.setAttribute('aria-labelledby',t.id);}});}}
tabs.forEach((tab,index)=>{{tab.addEventListener('click',event=>{{event.preventDefault();const id=tab.getAttribute('aria-controls');if(location.hash!=='#'+id)history.pushState(null,'','#'+id);selectTab(id)}});tab.addEventListener('keydown',event=>{{let target;if(event.key==='ArrowRight')target=(index+1)%tabs.length;else if(event.key==='ArrowLeft')target=(index+tabs.length-1)%tabs.length;else if(event.key==='Home')target=0;else if(event.key==='End')target=tabs.length-1;else return;event.preventDefault();tabs[target].focus();tabs[target].click();}});}});window.addEventListener('popstate',()=>selectTab(location.hash.slice(1)));window.addEventListener('hashchange',()=>selectTab(location.hash.slice(1)));selectTab(location.hash.slice(1));
const themeButton=document.getElementById('theme-toggle');
function setTheme(theme){{document.documentElement.dataset.theme=theme;themeButton.textContent=theme==='dark'?'Light theme':'Dark theme';try{{localStorage.setItem('vexx-dashboard-theme',theme)}}catch(e){{}}}}
let savedTheme=null;try{{savedTheme=localStorage.getItem('vexx-dashboard-theme')}}catch(e){{}}setTheme(savedTheme||((window.matchMedia&&window.matchMedia('(prefers-color-scheme: dark)').matches)?'dark':'light'));
themeButton.addEventListener('click',()=>setTheme(document.documentElement.dataset.theme==='dark'?'light':'dark'));
</script></body></html>'''.format(generated=generated, report_time=timestamp(REPORT), dol=esc(dol_status()),
                              matched=matched, total=total, percentage=(100.0 * matched / total if total else 0.0),
                              game_matched=game_matched, game_total=game_total,
                              game_percentage=(100.0 * game_matched / game_total if game_total else 0.0),
                              game_functions=integer(game, "matched_functions"), game_total_functions=integer(game, "total_functions"),
                              status_description=esc(status_description), status_segments=status_segments, status_legend=status_legend,
                              complete=complete, completed_units=completed_units, unit_count=len(units),
                              partial_nonmatching=partial_nonmatching, unstarted_nonmatching=unstarted_nonmatching,
                              matching_pct=matching_pct, partial_pct=partial_pct,
                              open_pct=max(0, 100 - matching_pct - partial_pct),
                              dol_short=esc(dol_status().split(" at generation time")[0]),
                              span_rows="\n".join(span_rows))
    # Load the separate data file before the dashboard interaction code.
    content = content.replace('<script>\nconst body=', '<script src="dashboard-data.js"></script><script>\nconst body=')
    pending = build_pending(units, statuses)
    content = content.replace("<!--PENDING-SECTION-->", pending_section(pending))
    content = content.replace("</script></body></html>", "</script><script>" + PENDING_SCRIPT + "</script></body></html>")
    OUTPUT.write_text(content, encoding="utf-8")
    DATA_OUTPUT.write_text("window.DASHBOARD_UNITS=" + json.dumps(unit_data, ensure_ascii=False, separators=(",", ":")) + ";\n"
                           + "window.DASHBOARD_PENDING=" + json.dumps(pending, ensure_ascii=False, separators=(",", ":")) + ";\n",
                           encoding="utf-8")
    print("Generated {} ({} reported game units)".format(OUTPUT, len(units)))
    for span in spans:
        if span["excluded_edge_bytes"] or span["missing_sources"]:
            print("Span {}: {} edge bytes excluded, {} report/source entries unavailable".format(
                span["number"], span["excluded_edge_bytes"], span["missing_sources"]))


if __name__ == "__main__":
    main()
