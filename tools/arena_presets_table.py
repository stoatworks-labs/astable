#!/usr/bin/env python3
"""
presets/arena.json from source/Presets.h, so Resolume's own preset menu and the
plugin's Preset control cannot disagree.

    tools/arena_presets_table.py           rewrite presets/arena.json
    tools/arena_presets_table.py --check   exit 1 if it is stale (tools/verify.sh)

Each row of Presets.h becomes an Arena preset that sets every control the row
covers AND the plugin's own Preset choice to the row's name. Choices are written
by option NAME: the row's number is looked up in presets/arena-schema.json's
`values`, never used as a position in the list, so a reordered list cannot shift
a preset onto the wrong option. The schema is harvested from Arena by
stoatworks-backend/resolume-presets/arena_presets.py. Arena-only presets, which
the plugin's table does not have, live in presets/arena-extra.json under "both"
(or the plugin's name) and are appended.

Arena lists a preset by its file name with any comma or full stop dropped, so a
row's name is written to the file without them, and a decimal point becomes a
hyphen ("LED 500 mm P2.6" is listed as "LED 500 mm P2-6", not "P26"); the
Preset choice it sets keeps the plugin's own spelling.

`keep` is what Presets.h says a preset leaves alone, plus Arena's own Opacity on
an effect. The kit writes every control it is not told to keep at its default,
so anything the Preset control leaves alone has to be named here.

After this, `arena_presets.py build <repo>` turns arena.json into the XML that
CMake compiles in.
"""
import json
import os
import pathlib
import re
import struct
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parent.parent

PLUGINS = [("SW Astable", "source", "AT01")]

# The columns of a Presets.h row (PresetParamId in Controls.h): the six channels,
# the patch bay and the yoke as one id run, then Brightness, by Arena's names.
ORDER = [
    "Ch1 Ra", "Ch1 Rb", "Ch1 C Decade", "Ch1 C Fine", "Ch1 CV Source", "Ch1 CV Depth",
    "Ch1 Mark-Space", "Ch1 Reset", "Ch1 Filter", "Ch1 Level", "Ch2 Ra", "Ch2 Rb", "Ch2 C Decade",
    "Ch2 C Fine", "Ch2 CV Source", "Ch2 CV Depth", "Ch2 Mark-Space", "Ch2 Reset", "Ch2 Filter",
    "Ch2 Level", "Ch3 Ra", "Ch3 Rb", "Ch3 C Decade", "Ch3 C Fine", "Ch3 CV Source", "Ch3 CV Depth",
    "Ch3 Mark-Space", "Ch3 Reset", "Ch3 Filter", "Ch3 Level", "Ch4 Ra", "Ch4 Rb", "Ch4 C Decade",
    "Ch4 C Fine", "Ch4 CV Source", "Ch4 CV Depth", "Ch4 Mark-Space", "Ch4 Reset", "Ch4 Filter",
    "Ch4 Level", "Ch5 Ra", "Ch5 Rb", "Ch5 C Decade", "Ch5 C Fine", "Ch5 CV Source", "Ch5 CV Depth",
    "Ch5 Mark-Space", "Ch5 Reset", "Ch5 Filter", "Ch5 Level", "Ch6 Ra", "Ch6 Rb", "Ch6 C Decade",
    "Ch6 C Fine", "Ch6 CV Source", "Ch6 CV Depth", "Ch6 Mark-Space", "Ch6 Reset", "Ch6 Filter",
    "Ch6 Level", "X Source", "Y Source", "Z Source", "X Gain", "Y Gain", "X Offset", "Y Offset",
    "Z Mode", "Coil X", "Coil Y", "Deflection Gain", "Amp Rail", "Brightness",
]

# Presets.h: a row covers the bench plus Brightness. The supply (Vcc), the audio
# routing and level, and the television's framing (Focus, Face Aspect, Corner
# Radius, Overscan) are the operator's.
KEEP = ["Vcc", "Audio", "Audio Gain", "Focus", "Face Aspect", "Corner Radius", "Overscan"]

# The phosphor is the operator's too, so the table's rows leave it alone (the
# kit's per-preset "leave"), but it is not kept outright: the Arena-only extras
# in presets/arena-extra.json pair a figure with a phosphor on purpose.
LEAVE = ["Phosphor", "Persistence"]


def keep_for(kind):
    return KEEP if kind == "source" else KEEP + ["Opacity"]


def file_name(name):
    """What Arena will list the preset as: its file name, without commas or full
    stops, and with a decimal point written as a hyphen."""
    name = re.sub(r"(?<=\d)\.(?=\d)", "-", name)
    return re.sub(r"\s+", " ", name.replace(",", "").replace(".", "")).strip()


def f32(v):
    """The shortest decimal that is the same float as the plugin's float."""
    t = struct.unpack("f", struct.pack("f", v))[0]
    for n in range(1, 10):
        s = float(f"{t:.{n}g}")
        if struct.unpack("f", struct.pack("f", s))[0] == t:
            return s
    return t


DUMP = r"""
#include "Presets.h"
#include <cstdio>
int main()
{
    for( const auto& p : astable::presets::kPresets )
    {
        std::printf( "%s", p.name );
        for( float v : p.v )
            std::printf( "\t%.9g", v );
        std::printf( "\n" );
    }
}
"""


def rows():
    """Presets.h builds its rows with constexpr functions (make, withFilter, ...),
    which no regex can read, so compile the table and print it. Needs a C++17
    compiler: $CXX, else c++."""
    with tempfile.TemporaryDirectory() as tmp:
        exe = os.path.join(tmp, "dump")
        cxx = os.environ.get("CXX", "c++")
        r = subprocess.run([cxx, "-std=c++17", "-I", str(ROOT / "source"), "-x", "c++", "-", "-o", exe],
                           input=DUMP, text=True, capture_output=True)
        if r.returncode != 0:
            sys.exit("could not compile the preset table:\n" + r.stderr)
        text = subprocess.run([exe], text=True, capture_output=True, check=True).stdout
    out = []
    for line in text.splitlines():
        name, *vals = line.split("\t")
        if len(vals) != len(ORDER):
            sys.exit(f"{name}: {len(vals)} values, expected {len(ORDER)}: update ORDER")
        out.append((name, [f32(float(v)) for v in vals]))
    return out


def option(p, value):
    """The name of the option a choice control stores as `value`."""
    for name, v in zip(p["options"], p["values"]):
        if v == value:
            return name
    sys.exit(f"{p['name']}: no option has the value {value}; re-harvest the schema")


def build():
    schema = json.loads((ROOT / "presets/arena-schema.json").read_text())
    extra = json.loads((ROOT / "presets/arena-extra.json").read_text())
    table = rows()
    out = {}
    for display, kind, uid in PLUGINS:
        by_name = {p["name"]: p for p in schema[display]["params"]}
        presets = []
        for index, (name, vals) in enumerate(table, start=1):
            params = {}
            for n, v in zip(ORDER, vals):
                if n not in by_name:
                    sys.exit(f"{display}: Arena shows no control named {n!r}; re-harvest or fix ORDER")
                p = by_name[n]
                if p["type"] == "choice":
                    params[n] = option(p, v)
                elif p["type"] == "bool":
                    params[n] = bool(v)
                else:
                    params[n] = v
            # Preset choice values are the row's place in the table, 1-based.
            if option(by_name["Preset"], float(index)) != name:
                sys.exit(f"{display}: Presets.h row {index} is {name}, but Arena's Preset choice "
                         f"stores {option(by_name['Preset'], float(index))} as {index}: re-harvest the schema")
            params["Preset"] = name
            presets.append({"name": file_name(name), "params": params, "leave": LEAVE})
        if len(by_name["Preset"]["options"]) != len(table) + 1:
            sys.exit(f"{display}: Arena lists {len(by_name['Preset']['options']) - 1} presets and "
                     f"Presets.h has {len(table)}: re-harvest the schema")
        for e in extra.get("both", []) + extra.get(display, []):
            params = dict(e["params"])
            bad = [k for k in params if k in keep_for(kind)]
            if bad:
                sys.exit(f"{display}: extra {e['name']!r} sets {bad}, which a preset keeps")
            missing = [k for k in params if k not in by_name]
            if missing:
                sys.exit(f"{display}: extra {e['name']!r} sets {missing}, which Arena does not show")
            presets.append(dict({"name": e["name"], "params": params},
                                **({"leave": e["leave"]} if "leave" in e else {})))
        out[display] = {"kind": kind, "uid": uid, "keep": keep_for(kind), "presets": presets}
    return json.dumps(out, indent=2) + "\n"


def main():
    want = build()
    path = ROOT / "presets/arena.json"
    if "--check" in sys.argv[1:]:
        if not path.exists() or path.read_text() != want:
            print("presets/arena.json is stale against source/Presets.h: run tools/arena_presets_table.py, "
                  "then arena_presets.py build")
            return 1
        print("   presets/arena.json agrees with source/Presets.h")
        return 0
    path.write_text(want)
    print(f"wrote {path}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
