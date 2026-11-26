#!/bin/bash
# Installer for System Monitor (Windows 11 style) on Raspberry Pi
set -e
SRC="$(cd "$(dirname "$0")" && pwd)"
if [ "$(id -u)" = "0" ]; then
  echo "Run this as your normal user (not with sudo). It will ask for sudo when needed."
  exit 1
fi

echo "==> Installing packages"
sudo apt-get update || echo "   (apt update had errors, continuing)"
if ! sudo apt-get install -y python3-gi python3-gi-cairo gir1.2-gtk-3.0 gir1.2-gtklayershell-0.1 xdg-utils; then
  for p in python3-gi python3-gi-cairo gir1.2-gtk-3.0 gir1.2-gtklayershell-0.1 xdg-utils; do
    sudo apt-get install -y "$p" || echo "   (could not install $p)"
  done
fi
sudo apt-get install -y fonts-open-sans || echo "   (Open Sans font not available, using system font)"
for p in ; do
  sudo apt-get install -y "$p" || echo "   ($p not available, skipping)"
done

echo "==> Installing app"
sudo install -d /opt/pi-sysmon
sudo install -m 644 "$SRC/pi_sysmon.py" /opt/pi-sysmon/pi_sysmon.py
printf '#!/bin/sh\nexec /usr/bin/python3 /opt/pi-sysmon/pi_sysmon.py "$@"\n' | sudo tee /usr/local/bin/pi-sysmon >/dev/null
sudo chmod 755 /usr/local/bin/pi-sysmon

echo "==> Adding menu entry and icon"
sudo install -D -m 644 "$SRC/pi-sysmon.svg" /usr/share/icons/hicolor/scalable/apps/pi-sysmon.svg
sudo gtk-update-icon-cache -f -t /usr/share/icons/hicolor >/dev/null 2>&1 || true
sudo tee /usr/share/applications/pi-sysmon.desktop >/dev/null <<'DESK'
[Desktop Entry]
Type=Application
Name=System Monitor
GenericName=Temperature and voltage
Comment=CPU temperature, input voltage and power status
Exec=pi-sysmon 
Icon=pi-sysmon
Terminal=false
Categories=System;Monitor;GTK;
StartupWMClass=pi-sysmon
StartupNotify=true
DESK
sudo update-desktop-database -q /usr/share/applications 2>/dev/null || true

echo "==> Building the taskbar readout"
sudo apt-get install -y g++ pkg-config libgtkmm-3.0-dev || echo "   (some build packages could not be installed)"
sudo apt-get install -y wf-panel-pi-dev 2>/dev/null || echo "   (wf-panel-pi-dev not available, using built-in headers)"
PDIR=""
for f in /usr/lib/*/wf-panel-pi/*.so /usr/lib/wf-panel-pi/*.so; do
  if [ -f "$f" ]; then PDIR="$(dirname "$f")"; break; fi
done
if [ -z "$PDIR" ]; then
  echo "   Could not find the wf-panel-pi plugin folder. Is this Raspberry Pi OS with the Wayland desktop?"
else
  BUILD="$(mktemp -d)"
  if pkg-config --exists wf-panel-pi; then
    INC="$(pkg-config --cflags wf-panel-pi)"
  else
    INC="-I$SRC/plugin/compat"
  fi
  if g++ -std=c++17 -shared -fPIC -O2 -o "$BUILD/libpisysmon.so" "$SRC/plugin/pisysmon.cpp" \
       $INC $(pkg-config --cflags --libs gtkmm-3.0 gio-2.0); then
    sudo install -m 644 "$BUILD/libpisysmon.so" "$PDIR/libpisysmon.so"
    echo "   Installed $PDIR/libpisysmon.so"
    sudo install -m 644 "$SRC/setup_panel.py" /opt/pi-sysmon/setup_panel.py
    python3 /opt/pi-sysmon/setup_panel.py
  else
    echo "   The taskbar readout could not be built. The details panel still works: run pi-sysmon"
  fi
  rm -rf "$BUILD"
fi
mkdir -p "$HOME/.config/autostart"
printf '[Desktop Entry]\nType=Application\nName=System monitor\nExec=pi-sysmon --background\nNoDisplay=true\n' > "$HOME/.config/autostart/pi-sysmon.desktop"
pkill -f /opt/pi-sysmon/pi_sysmon.py 2>/dev/null || true
if [ -n "$WAYLAND_DISPLAY" ] || [ -n "$DISPLAY" ]; then
  (setsid pi-sysmon --background >/dev/null 2>&1 &)
fi

echo
echo "Done. Look next to the clock on the taskbar, and click the readout for details."
