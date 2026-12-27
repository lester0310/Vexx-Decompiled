"""History tab of the dashboard: past progress from analysis-notes/dashboard-history.jsonl.

Every run of generate_dashboard.py adds one snapshot, so the tab grows by itself.
"""

from data_progress import KEPT_OUT

KEPT_OUT_BYTES = sum(size for _, size, _ in KEPT_OUT)

# Original files that are one source file here: (time in UTC, files, all). New snapshots store the figure themselves;
# these rows are for the older ones and come from the versions of tools/names/source_files.tsv in git.
FILES_BEFORE = [
    ("2026-12-25 23:31", 141, 256), ("2026-12-26 00:38", 142, 256), ("2026-12-26 00:49", 143, 256),
    ("2026-12-26 01:00", 146, 256), ("2026-12-26 01:15", 151, 256), ("2026-12-26 01:28", 154, 256),
    ("2026-12-26 01:39", 156, 256), ("2026-12-26 01:39", 157, 256), ("2026-12-26 01:51", 161, 257),
    ("2026-12-26 01:51", 162, 257), ("2026-12-26 02:01", 164, 257), ("2026-12-26 02:05", 165, 257),
    ("2026-12-26 02:16", 175, 261), ("2026-12-26 02:18", 176, 261), ("2026-12-26 02:23", 180, 262),
    ("2026-12-26 02:27", 182, 262), ("2026-12-26 02:35", 183, 262), ("2026-12-26 02:42", 187, 262),
    ("2026-12-26 02:48", 192, 262), ("2026-12-26 02:52", 193, 262), ("2026-12-26 03:06", 194, 261),
    ("2026-12-26 03:16", 195, 261), ("2026-12-26 03:23", 196, 261), ("2026-12-26 03:33", 197, 261),
    ("2026-12-26 03:53", 198, 261), ("2026-12-26 04:05", 201, 261), ("2026-12-26 04:12", 204, 261),
    ("2026-12-26 04:28", 207, 261), ("2026-12-26 04:33", 208, 261), ("2026-12-26 04:41", 210, 261),
    ("2026-12-26 04:52", 211, 261), ("2026-12-26 04:55", 212, 261), ("2026-12-26 05:05", 214, 261),
]


def files_at(entry):
    """[files, all] of a snapshot, or None when it was not counted yet."""
    if entry.get("files"):
        return entry["files"]
    time = entry["time"][:16]
    if time > FILES_BEFORE[-1][0]:
        return None
    return next(([done, total] for start, done, total in reversed(FILES_BEFORE) if start <= time), None)


def data_at(entry):
    """[bytes from the source, all] of a snapshot. Until 2026-12-27 the total held the content that stays out on purpose; take it off there too."""
    if not entry.get("data") or "data_kept_out" in entry:
        return entry.get("data")
    done, total = entry["data"]
    return [done, total - KEPT_OUT_BYTES]


def compact(history):
    """Small rows for the page: time, units, code bytes, functions, named functions, data, original files, areas.

    The code outside the ten areas is not stored in a snapshot. It is the total minus the areas.
    Old snapshots have no names, data or original files (None): all were first counted on 2026-12-25.
    """
    rows = []
    for entry in history:
        if not entry.get("time") or not entry.get("total_bytes"):
            continue
        spans = {int(n): list(pair) for n, pair in entry.get("spans", {}).items()}
        if spans:
            spans[0] = [max(0, entry["matched_bytes"] - sum(p[0] for p in spans.values())),
                        max(0, entry["total_bytes"] - sum(p[1] for p in spans.values()))]
        rows.append({"t": entry["time"].replace(" UTC", "Z").replace(" ", "T"),
                     "u": [entry.get("matching_units"), entry.get("total_units")],
                     "b": [entry["matched_bytes"], entry["total_bytes"]],
                     "f": [entry.get("functions_matched"), entry.get("functions_total")],
                     "n": [entry["functions_named"], entry["functions_nameable"]] if entry.get("functions_nameable") else None,
                     "d": data_at(entry),
                     "o": files_at(entry),
                     "s": spans})
    rows.sort(key=lambda row: row["t"])
    return rows


SECTION = """<section id="history"><div class="section-heading"><h2>History</h2><span class="eyebrow" id="h-range"></span></div>
<p class="section-copy">Move the slider to see the project as it was at any earlier snapshot. A snapshot is added each time the dashboard is generated. Names, data and original files are counted since 25 December 2026. The number of source units falls while small pieces are joined into the original files.</p>
<div class="panel history-panel"><div class="history-days" id="h-days" role="group" aria-label="Jump to the end of a day"></div>
<svg id="h-chart" viewBox="0 0 1000 200" role="img" aria-label="Progress over time"></svg>
<div class="status-legend"><span><i class="dot" style="background:#4b83df"></i>Code matched</span><span><i class="dot" style="background:#43856f"></i>Functions exact</span><span><i class="dot" style="background:#d49b37"></i>Functions with a name</span><span><i class="dot" style="background:#b05fc0"></i>Data in the source</span><span><i class="dot" style="background:#d2553f"></i>Original files in one piece</span></div>
<div class="history-controls"><button type="button" id="h-play">Play</button><button type="button" id="h-back" aria-label="Previous snapshot">‹</button><input type="range" id="h-slider" min="0" value="0" step="1" aria-label="Snapshot"><button type="button" id="h-forward" aria-label="Next snapshot">›</button></div>
<div class="history-now"><strong id="h-date" aria-live="polite"></strong><label>Compare with <select id="h-compare"></select></label></div></div>
<div class="history-grid"><div class="panel table-wrap"><table class="history-table"><thead><tr><th>Measure</th><th class="num" id="h-left"></th><th class="num" id="h-right"></th><th class="num">Change</th></tr></thead><tbody id="h-rows"></tbody></table></div>
<div class="panel" id="h-map">@@HISTORY_MAP@@<p class="section-copy">Matched code at the chosen moment. The areas have the size they have today.</p></div></div></section>"""

CSS = """
.history-controls{display:flex;gap:.6rem;align-items:center;margin-top:1rem}.history-controls input{flex:1;min-width:0;padding:0;accent-color:var(--accent)}.history-controls button{min-width:44px}#h-play{min-width:5.2rem;background:var(--accent);color:var(--bg);border-color:var(--accent);font-weight:650}.history-now{display:flex;justify-content:space-between;align-items:center;gap:1rem;flex-wrap:wrap;margin-top:.9rem}.history-now strong{font-size:1.25rem;font-variant-numeric:tabular-nums}.history-now label{font-size:.82rem;color:var(--muted)}.history-now select{margin-left:.4rem}
.history-days{display:flex;gap:.4rem;flex-wrap:wrap;margin-bottom:.8rem}.history-days button{min-height:34px;padding:.25rem .8rem;font-size:.8rem;border-radius:99px}.history-days button[aria-pressed="true"]{background:var(--accent-soft);color:var(--accent);border-color:var(--accent)}#h-chart{width:100%;height:auto;display:block}#h-chart text{font-size:13px;fill:var(--muted)}#h-chart .grid{stroke:var(--border)}#h-chart .cursor{stroke:var(--text);stroke-width:1.5}
.history-grid{display:grid;grid-template-columns:3fr 2fr;gap:1rem;margin-top:1rem;align-items:start}.history-grid>*{min-width:0}.history-table thead{position:static}.history-table .num{text-align:right;font-variant-numeric:tabular-nums}.history-table td:nth-child(n+2){white-space:nowrap}.history-table small{display:block;color:var(--muted)}.gain{color:#25734f;font-weight:700}:root[data-theme="dark"] .gain{color:#9fdcbc}#h-map .map-section{cursor:default}#h-map .map-section:hover rect{stroke:var(--surface);stroke-width:1.5}@media(max-width:900px){.history-grid{grid-template-columns:1fr}}
"""

SCRIPT = r"""
(function(){
const H=window.DASHBOARD_HISTORY||[];const $=id=>document.getElementById(id);if(!H.length)return;
const slider=$('h-slider'),compare=$('h-compare'),play=$('h-play'),chart=$('h-chart'),last=H.length-1;
const when=H.map(r=>new Date(r.t));const T0=+when[0],T1=Math.max(+when[last],T0+1);
const full=new Intl.DateTimeFormat(undefined,{weekday:'short',day:'numeric',month:'short',year:'numeric',hour:'2-digit',minute:'2-digit'});
const short=new Intl.DateTimeFormat(undefined,{day:'numeric',month:'short'});
const pct=p=>p&&p[1]?100*p[0]/p[1]:null;const show=v=>v==null?'—':(v<100?Math.min(v,99.99):100).toFixed(2)+'%';
const days=[];when.forEach((d,i)=>{const label=short.format(d);if(days.length&&days[days.length-1].label===label)days[days.length-1].i=i;else days.push({label,i})});
$('h-range').textContent=H.length.toLocaleString()+' snapshots since '+short.format(when[0]);
// chart
const X=d=>45+(+d-T0)/(T1-T0)*940,Y=v=>175-v/100*160;let svg='';
[0,25,50,75,100].forEach(v=>{svg+='<line class="grid" x1="45" x2="985" y1="'+Y(v)+'" y2="'+Y(v)+'"/><text x="38" y="'+(Y(v)+4)+'" text-anchor="end">'+v+'%</text>'});
days.forEach((d,k)=>{const x=X(when[k?days[k-1].i+1:0]);if(k===0||x-X(when[days[k-1].i])>=0)if(days.length<16||k%Math.ceil(days.length/12)===0)svg+='<text x="'+x.toFixed(1)+'" y="195"'+(x>930?' text-anchor="end"':'')+'>'+d.label+'</text>'});
[['b','#4b83df'],['f','#43856f'],['n','#d49b37'],['d','#b05fc0'],['o','#d2553f']].forEach(([key,color])=>{const p=H.map((r,i)=>pct(r[key])==null?null:X(when[i]).toFixed(1)+','+Y(pct(r[key])).toFixed(1)).filter(Boolean);
 svg+=p.length>1?'<polyline fill="none" stroke="'+color+'" stroke-width="2.5" stroke-linejoin="round" points="'+p.join(' ')+'"/>':'';});
chart.innerHTML=svg+'<line class="cursor" id="h-cursor" y1="15" y2="175"/>';const cursor=$('h-cursor');
chart.addEventListener('click',e=>{const r=chart.getBoundingClientRect(),x=(e.clientX-r.left)/r.width*1000,t=T0+(x-45)/940*(T1-T0);let best=0;when.forEach((d,i)=>{if(Math.abs(+d-t)<Math.abs(+when[best]-t))best=i});stop();go(best)});
// controls
slider.max=last;compare.append(...[{label:'Latest',i:last}].concat(days.slice(0,-1).reverse().map(d=>({label:'End of '+d.label,i:d.i})),[{label:'First snapshot',i:0}]).map(o=>{const e=document.createElement('option');e.value=o.i;e.textContent=o.label;return e}));
const chips=days.map(d=>{const b=document.createElement('button');b.type='button';b.textContent=d.label;b.addEventListener('click',()=>{stop();go(d.i)});$('h-days').appendChild(b);return b});
const sections=[...document.querySelectorAll('#h-map .map-section')].map(g=>{const r=g.querySelectorAll('rect');return{n:g.dataset.key==='other'?0:+g.dataset.key.slice(4),fill:r[1],y:+r[0].getAttribute('y'),h:+r[0].getAttribute('height'),label:g.querySelector('.map-pct-label')}});
const measures=[['Code matched','b',' B'],['Functions exact','f',''],['Complete units','u',''],['Functions with a name','n',''],['Data in the source','d',' B'],['Original files in one piece','o','']];
function cell(tr,main,note,cls){const td=document.createElement('td');td.className=cls||'num';td.append(main);if(note){const s=document.createElement('small');s.textContent=note;td.append(s)}tr.append(td)}
function change(a,b){const d=b-a;return Math.abs(d)<.005?'0.00':(d>0?'+':'−')+Math.abs(d).toFixed(2)}
let at=last,timer=null;
function go(i){at=Math.max(0,Math.min(last,i));slider.value=at;const r=H[at],other=+compare.value,first=Math.min(at,other),second=Math.max(at,other),A=H[first],B=H[second];
 slider.setAttribute('aria-valuetext',full.format(when[at]));$('h-date').textContent=full.format(when[at]);$('h-left').textContent=full.format(when[first]);$('h-right').textContent=first===second?'Same snapshot':full.format(when[second]);
 cursor.setAttribute('x1',X(when[at]));cursor.setAttribute('x2',X(when[at]));
 chips.forEach((b,k)=>b.setAttribute('aria-pressed',String(at<=days[k].i&&(k===0||at>days[k-1].i))));
 $('h-rows').replaceChildren(...measures.map(([label,key,unit])=>{const tr=document.createElement('tr'),a=A[key],b=B[key],pa=pct(a),pb=pct(b);cell(tr,label,null,'measure');
  const count=v=>v?v[0].toLocaleString()+' / '+v[1].toLocaleString()+unit:'not counted yet';cell(tr,show(pa),count(a));cell(tr,show(pb),count(b));
  const both=pa!=null&&pb!=null,span=document.createElement('span');span.textContent=both?change(pa,pb)+' points':'—';if(both&&pb-pa>=.005)span.className='gain';const n=both?b[0]-a[0]:0;cell(tr,span,both?(n<0?'−':'+')+Math.abs(n).toLocaleString()+unit:null);return tr}));
 sections.forEach(s=>{const v=pct(r.s[s.n]);const f=(v||0)/100;s.fill.setAttribute('y',(s.y+s.h*(1-f)).toFixed(1));s.fill.setAttribute('height',(s.h*f).toFixed(1));if(s.label)s.label.textContent=v==null?'—':(v<100?Math.min(v,99.9):100).toFixed(1)+'%'});
 $('h-back').disabled=at===0;$('h-forward').disabled=at===last}
function stop(){clearInterval(timer);timer=null;play.textContent='Play'}
play.addEventListener('click',()=>{if(timer)return stop();if(at===last)go(0);play.textContent='Pause';const t=+when[at],step=(T1-t)/100;let clock=t;
 timer=setInterval(()=>{clock+=step;let i=at;while(i<last&&+when[i+1]<=clock)i++;if(clock>=T1)i=last;if(i!==at)go(i);if(at===last)stop()},90)});
slider.addEventListener('input',()=>{stop();go(+slider.value)});compare.addEventListener('change',()=>go(at));
$('h-back').addEventListener('click',()=>{stop();go(at-1)});$('h-forward').addEventListener('click',()=>{stop();go(at+1)});
document.querySelectorAll('[role="tab"]').forEach(t=>t.addEventListener('click',stop));
compare.value=last;go(days.length>1?days[days.length-2].i:last);
})();
"""
