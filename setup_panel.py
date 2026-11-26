#!/usr/bin/python3
# Adds the temperature and voltage readout to the taskbar, just left of the clock (or removes it with --remove).
import os
import sys
from gi.repository import GLib

HOME = os.path.expanduser("~")
INI = os.path.join(HOME, ".config", "wf-panel-pi", "wf-panel-pi.ini")
SYS = "/etc/xdg/wf-panel-pi/wf-panel-pi.ini"
DEF_RIGHT = ("tray power ejecter updater spacing2 connect spacing2 bluetooth spacing2 netman spacing2 "
             "volumepulse spacing2 clock spacing2 batt spacing2 squeek")


def get_right():
    for path in (INI, SYS):
        kf = GLib.KeyFile()
        try:
            kf.load_from_file(path, GLib.KeyFileFlags.KEEP_COMMENTS)
            return kf.get_string("panel", "widgets_right").split()
        except GLib.Error:
            continue
    return DEF_RIGHT.split()


def save_right(items):
    kf = GLib.KeyFile()
    try:
        kf.load_from_file(INI, GLib.KeyFileFlags.KEEP_COMMENTS)
    except GLib.Error:
        pass
    kf.set_string("panel", "widgets_right", " ".join(items))
    os.makedirs(os.path.dirname(INI), exist_ok=True)
    kf.save_to_file(INI)


def main():
    items = get_right()
    if "--remove" in sys.argv:
        out = []
        for i, w in enumerate(items):
            if w == "pisysmon":
                # drop the spacer we added after it
                if i + 1 < len(items) and items[i + 1] == "spacing2":
                    items[i + 1] = "__drop__"
                continue
            if w != "__drop__":
                out.append(w)
        save_right(out)
        print("  Taskbar: temperature and voltage readout removed")
        return
    if "pisysmon" in items:
        print("  Taskbar: readout already there")
        return
    pos = items.index("clock") if "clock" in items else len(items)
    items[pos:pos] = ["pisysmon", "spacing2"]
    save_right(items)
    print("  Taskbar: temperature and voltage readout added next to the clock")


if __name__ == "__main__":
    main()
