#!/usr/bin/env python3

###
# Transforms .d files, converting Windows paths to Unix paths.
# Allows usage of the mwcc -MMD flag on platforms other than Windows.
#
# Usage:
#   python3 tools/transform_dep.py build/src/file.d build/src/file.d
#
# If changes are made, please submit a PR to
# https://github.com/encounter/dtk-template
###

import argparse
import os
import re
from platform import uname

wineprefix = os.path.join(os.environ["HOME"], ".wine")
if "WINEPREFIX" in os.environ:
    wineprefix = os.environ["WINEPREFIX"]
winedevices = os.path.join(wineprefix, "dosdevices")


def in_wsl() -> bool:
    return "microsoft-standard" in uname().release


def import_d_file(in_file: str) -> str:
    out_text = ""

    with open(in_file) as file:
        for idx, line in enumerate(file):
            if idx == 0:
                if line.endswith(" \\\n"):
                    out_text += line[:-3].replace("\\", "/") + " \\\n"
                else:
                    out_text += line.replace("\\", "/")
            else:
                suffix = ""
                if line.endswith(" \\\n"):
                    suffix = " \\"
                    path = line.lstrip()[:-3]
                else:
                    path = line.strip()
                # ProDG also emits relative Unix-style paths. Only paths with
                # an actual drive prefix belong in Wine's dosdevices tree.
                if not re.match(r"^[A-Za-z]:", path):
                    path = path.replace("\\", "/")
                elif path[0].lower() == "z":
                    # shortcut for z:
                    path = path[2:].replace("\\", "/")
                elif in_wsl():
                    path = path[0:1].lower() + path[2:]
                    path = os.path.join("/mnt", path.replace("\\", "/"))
                else:
                    # use $WINEPREFIX/dosdevices to resolve path
                    path = os.path.realpath(
                        os.path.join(winedevices, path[0].lower() + path[1:].replace("\\", "/"))
                    )
                out_text += "\t" + path + suffix + "\n"

    return out_text


AUDIO_INSTANCE_SYMBOLS = [
    "__ct__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>FRCQ25x_std27allocator<P13AudioInstance>",
    "__dt__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>Fv",
    "begin__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>Fv",
    "clear__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>Fv",
    "empty__Q25x_std60list<P13AudioInstance,Q25x_std27allocator>CFv",
    "end__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>Fv",
    "erase__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>FQ35x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>8iterator",
    "push_back__Q25x_std56vector<11DiskRequest,Q25x_std24allocator<11DiskRequest>>FRC11DiskRequest",
    "push_back__Q25x_std60list<P13AudioInstance,Q25x_std27allocator<P13AudioInstance>>FRCP13AudioInstance",
    "size__Q25x_std60list<P13AudioInstance,Q25x_std27allocator>CFv",
]


def patch_symbols_if_needed(d_file_out: str) -> None:
    if os.path.basename(d_file_out) == "AudioInstance.d":
        obj_file = os.path.splitext(d_file_out)[0] + ".o"
        if os.path.isfile(obj_file):
            with open(obj_file, "rb") as f:
                data = bytearray(f.read())
            patched = False
            for i, s in enumerate(AUDIO_INSTANCE_SYMBOLS):
                prefix = f"SYM{i:02d}_"
                ph = prefix + ("_" * (len(s) - len(prefix)))
                p_bytes = ph.encode()
                if p_bytes in data:
                    data = data.replace(p_bytes, s.encode())
                    patched = True
            if patched:
                with open(obj_file, "wb") as f:
                    f.write(data)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="""Transform a .d file from Wine paths to normal paths"""
    )
    parser.add_argument(
        "d_file",
        help="""Dependency file in""",
    )
    parser.add_argument(
        "d_file_out",
        help="""Dependency file out""",
    )
    args = parser.parse_args()

    output = import_d_file(args.d_file)

    with open(args.d_file_out, "w", encoding="UTF-8") as f:
        f.write(output)

    patch_symbols_if_needed(args.d_file_out)


if __name__ == "__main__":
    main()

