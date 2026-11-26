#!/bin/bash
# Removes System Monitor.
SRC="$(cd "$(dirname "$0")" && pwd)"
if [ "$(id -u)" = "0" ]; then
  echo "Run this as your normal user (not with sudo)."
  exit 1
fi

echo "==> Removing the taskbar readout"
pkill -f /opt/pi-sysmon/pi_sysmon.py 2>/dev/null || true
[ -f /opt/pi-sysmon/setup_panel.py ] && python3 /opt/pi-sysmon/setup_panel.py --remove
sleep 1
for f in /usr/lib/*/wf-panel-pi/libpisysmon.so /usr/lib/wf-panel-pi/libpisysmon.so; do
  [ -f "$f" ] && sudo rm -f "$f"
done
rm -f "$HOME/.config/autostart/pi-sysmon.desktop"

sudo rm -rf /opt/pi-sysmon /usr/local/bin/pi-sysmon /usr/share/applications/pi-sysmon.desktop \
  /usr/share/icons/hicolor/scalable/apps/pi-sysmon.svg
sudo update-desktop-database -q /usr/share/applications 2>/dev/null || true
echo "System Monitor removed. Your settings are still in ~/.config/pi-sysmon (delete that folder to remove them)."
