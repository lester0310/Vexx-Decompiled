"""Draws the two pictures of README.md from the dashboard data (GitHub cannot run the dashboard page).

generate_dashboard.py calls write_images() on every run. Each picture has a light and a dark file, and the
README picks one with <picture>. The files are plain SVG without scripts.
"""
from pathlib import Path
from xml.sax.saxutils import escape

FOLDER = Path(__file__).resolve().parent.parent / "docs/images/progress"
THEMES = {
    "light": {"surface": "#ffffff", "border": "#dfe3eb", "text": "#191c22", "muted": "#555f70", "bar": "#e5e9f0", "accent": "#345f9c", "soft": "#e7efff", "fill": 0.85},
    "dark": {"surface": "#1b1e24", "border": "#343943", "text": "#e3e2e9", "muted": "#aeb5c2", "bar": "#353943", "accent": "#a9c7ff", "soft": "#28364d", "fill": 0.55},
}
FONT = "-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,Helvetica,Arial,sans-serif"
WIDTH = 900
DATA_COLORS = {"constants": "#4b83df", "tables": "#d49b37", "memory": "#7470d0"}


def percent(part, whole):
    return 100.0 * part / whole if whole else 0.0


def whole_percent(value):
    """No decimals, but 99.9 is shown as 99, never as 100."""
    return "{:.0f}%".format(value if value >= 100 else min(value, 99))


def exact_percent(value):
    """One decimal, but 99.99 is shown as 99.9, and a finished value as 100%."""
    return "100%" if value >= 100 else "{:.1f}%".format(min(value, 99.9))


def text(x, y, value, size, color, weight=400, anchor="start"):
    return '<text x="{:.1f}" y="{:.1f}" font-size="{}" font-weight="{}" fill="{}" text-anchor="{}">{}</text>'.format(
        x, y, size, weight, color, anchor, escape(str(value)))


def rect(x, y, w, h, color, radius=0, extra=""):
    return '<rect x="{:.1f}" y="{:.1f}" width="{:.1f}" height="{:.1f}" rx="{}" fill="{}" {}/>'.format(x, y, max(0, w), max(0, h), radius, color, extra)


def picture(height, title, body, c):
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" width="{w}" height="{h}" role="img" font-family="{f}"><title>{t}</title>'
            '{panel}{body}</svg>\n').format(w=WIDTH, h=height, f=FONT, t=escape(title), body="".join(body),
                                           panel=rect(.5, .5, WIDTH - 1, height - 1, c["surface"], 14, 'stroke="{}"'.format(c["border"])))


def bar(x, y, w, h, parts, c, key):
    """A rounded bar. parts: [(percent, color)]"""
    out = '<clipPath id="{}"><rect x="{}" y="{}" width="{}" height="{}" rx="{}"/></clipPath><g clip-path="url(#{})">'.format(key, x, y, w, h, h / 2, key)
    out += rect(x, y, w, h, c["bar"])
    for value, color in parts:
        out += rect(x, y, w * value / 100, h, color)
        x += w * value / 100
    return out + "</g>"


def summary(code, naming, data, files, date, c):
    """The finished work at the top of the first picture: code, data, names and source files."""
    done = code[0] == code[1] and data["done"] == data["total"]
    out = [text(28, 48, "The whole game comes from this source" if done else "Progress of the decompilation", 22, c["text"], 650),
           text(WIDTH - 28, 47, "Updated " + date, 12, c["muted"], 400, "end")]
    tiles = [("Code matches retail", code[0], code[1], "functions"), ("Planned data", round(data["done"] / 1000), round(data["total"] / 1000), "KB"),
             ("Functions with a name", naming["named"], naming["total"], "functions"), ("Original files whole", files["whole"], files["total"], "files")]
    width = (WIDTH - 56 - 36) / 4
    for i, (title, part, whole, unit) in enumerate(tiles):
        x, value = 28 + i * (width + 12), percent(part, whole)
        out += [rect(x, 66, width, 112, c["soft"], 10), text(x + 14, 90, title, 13, c["text"], 600), text(x + 14, 130, exact_percent(value), 34, c["text"], 750),
                text(x + 14, 150, "{:,} of {:,} {}".format(part, whole, unit), 12, c["muted"]), bar(x + 14, 160, width - 28, 6, [(value, "#43856f")], c, "s{}".format(i))]
    return out


def phase_picture(code, naming, data, files, steps, kinds, colors, date, c):
    """The finished work, then the "Current phase" panel of the overview."""
    total, named = naming["total"], naming["named"]
    pct = percent(named, total)
    top = 186
    out = summary(code, naming, data, files, date, c) + ['<g transform="translate(0 {})">'.format(top)]
    out += [rect(28, 24, 122, 24, c["soft"], 12), text(89, 40.5, "CURRENT PHASE", 11, c["accent"], 700, "middle"),
           text(28, 80, "From matching code to readable source", 22, c["text"], 650),
           text(28, 146, exact_percent(pct), 58, c["text"], 750),
           text(222, 122, "{:,} of {:,} functions have a name.".format(named, total), 16, c["text"], 600),
           text(222, 145, "{:,} are still called by their address.".format(total - named) if named < total else "None is called by its address any more.", 15, c["muted"])]
    shown = [(naming["counts"][key], label, color) for key, label, color in kinds if naming["counts"][key]]
    out.append(bar(28, 166, WIDTH - 56, 18, [(percent(n, total), color) for n, _, color in shown], c, "all"))
    left = [(total - named, "Still an address (fn_…)", c["bar"])] if named < total else []
    column = (WIDTH - 56) / len(shown + left)
    for i, (n, label, color) in enumerate(shown + left):
        x = 28 + i * column
        out += ['<circle cx="{:.1f}" cy="207" r="4.5" fill="{}" stroke="{}"/>'.format(x + 5, color, c["muted"] if i == len(shown) else color),
                text(x + 16, 211.5, "{:,}".format(n), 13, c["text"], 700), text(x + 16, 228, label, 12, c["muted"])]
    column = (WIDTH - 56 + 12) / len(steps)
    state_colors = {"done": "#43856f", "current": c["accent"], "next": c["border"]}
    for i, (number, title, state) in enumerate(steps):
        x = 28 + i * column
        out += [rect(x, 250, column - 12, 3, state_colors[state]),
                text(x, 272, ("Steps " if "–" in number else "Step ") + number, 13, c["text"], 700),
                text(x + column - 12, 272, {"done": "Done", "current": "Now", "next": "Next"}[state], 11,
                     c["accent"] if state == "current" else c["muted"], 700, "end")]
        out += [text(x, 290 + 15 * k, line, 12, c["muted"]) for k, line in enumerate(wrap(title, (column - 12) / 6.1))]
    out.append(text(28, 350, "Names by area of the game", 15, c["text"], 700))
    for i, area in enumerate(naming["areas"]):
        x, y = 28 + (i % 2) * 432, 376 + (i // 2) * 38
        value = percent(area["named"], area["total"])
        out += [text(x, y, area["title"], 13, c["text"]), text(x + 368, y, "{:,} / {:,}".format(area["named"], area["total"]), 12, c["muted"], 400, "end"),
                text(x + 412, y + 7, whole_percent(value), 14, c["text"], 700, "end"),
                bar(x, y + 7, 368, 8, [(value, colors[area["number"]])], c, "a{}".format(i))]
    y = 376 + ((len(naming["areas"]) + 1) // 2) * 38 + 12
    out += [rect(28, y - 10, WIDTH - 56, 1, c["border"]), text(28, y + 20, "Data inside the program", 15, c["text"], 700),
            text(28, y + 58, exact_percent(percent(data["done"], data["total"])), 30, c["text"], 750),
            text(28, y + 78, "{:,} of {:,} KB are defined".format(round(data["done"] / 1000), round(data["total"] / 1000)), 12, c["muted"]),
            text(28, y + 94, "in the source", 12, c["muted"])]
    for i, kind in enumerate(data["kinds"]):
        row, value = y + 20 + i * 30, percent(kind["done"], kind["total"])
        out += [text(230, row, kind["title"], 13, c["text"]),
                text(WIDTH - 76, row, "{:,} / {:,} KB".format(round(kind["done"] / 1000), round(kind["total"] / 1000)), 12, c["muted"], 400, "end"),
                text(WIDTH - 28, row + 7, whole_percent(value), 14, c["text"], 700, "end"),
                bar(230, row + 7, WIDTH - 76 - 230, 8, [(value, DATA_COLORS[kind["key"]])], c, "d{}".format(i))]
    y += 124
    value = percent(files["whole"], files["total"])
    out += [rect(28, y - 10, WIDTH - 56, 1, c["border"]), text(28, y + 20, "Original source files", 15, c["text"], 700),
            text(28, y + 58, exact_percent(value), 30, c["text"], 750),
            text(230, y + 34, "{:,} of {:,} original files are one source file here again".format(files["whole"], files["total"]), 13, c["text"]),
            bar(230, y + 46, WIDTH - 28 - 230, 8, [(value, "#43856f")], c, "f"),
            text(230, y + 74, "The small pieces of the matching phase are joined into them.", 12, c["muted"])]
    height = y + 92 + top
    return picture(height, "{:,} of {:,} functions match retail, and {:,} of {:,} have a name".format(code[0], code[1], named, total), out + ["</g>"], c)


def wrap(value, limit):
    lines = [""]
    for word in value.split():
        if lines[-1] and len(lines[-1]) + 1 + len(word) > limit:
            lines.append(word)
        else:
            lines[-1] = (lines[-1] + " " + word).strip()
    return lines


def map_picture(sections, rects, naming, c):
    """Two maps next to each other: functions with a name, and code that matches retail."""
    areas = {area["number"]: area for area in naming["areas"]}
    side, top, out = 412, 62, []
    for left, title, by_name in ((28, "Functions with a name", True), (WIDTH - 28 - side, "Code that matches retail", False)):
        out.append(text(left, 42, title, 17, c["text"], 700))
        for s in sections:
            x, y, w, h = (v * side / 1000 for v in rects[s["key"]])
            x, y = x + left, y + top
            area = areas.get(s["number"], {"named": 0, "total": 0})
            pct = percent(area["named"], area["total"]) if by_name else percent(s["matched"], s["reported"])
            fill = h * pct / 100
            out += [rect(x, y, w, h, s["color"], 0, 'fill-opacity="0.18" stroke="{}" stroke-width="2"'.format(c["surface"])),
                    rect(x + 1, y + h - fill, w - 2, fill - 1, s["color"], 0, 'fill-opacity="{}"'.format(c["fill"]))]
            lines = wrap(s["title"], w / 6.2) if w > 85 else []
            if len(lines) * 13 + 24 > h or any(len(line) * 5.9 > w for line in lines):
                lines = []
            y0 = y + h / 2 - len(lines) * 6.5 + 6
            label = "100%" if pct >= 100 else "{:.1f}%".format(min(pct, 99.9))
            out.append(text(x + w / 2, y0, label, 17 if w > 85 else 14, c["text"], 750, "middle"))
            out += [text(x + w / 2, y0 + 15 + 13 * k, line, 11, c["text"], 500, "middle") for k, line in enumerate(lines)]
    out.append(text(28, top + side + 26, "The size of a section is its share of the game code. The fill shows the progress.", 12, c["muted"]))
    return picture(top + side + 44, "Progress map of the game code, by area", out, c)


def write_images(code, naming, data, files, steps, kinds, colors, sections, rects, date, folder=FOLDER):
    folder.mkdir(parents=True, exist_ok=True)
    for theme, c in THEMES.items():
        (folder / "phase-{}.svg".format(theme)).write_text(phase_picture(code, naming, data, files, steps, kinds, colors, date, c), encoding="utf-8")
        (folder / "map-{}.svg".format(theme)).write_text(map_picture(sections, rects, naming, c), encoding="utf-8")
