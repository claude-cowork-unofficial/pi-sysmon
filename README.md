# pi-sysmon

A Windows 11 taskbar style temperature and voltage readout for the Raspberry Pi (built for the Pi 5, works on other Pis running Raspberry Pi OS). Native GTK app with the Windows 11 dark look, made to match [pi-explorer](https://github.com/wvfouram/pi-explorer) and [pi-taskmgr](https://github.com/wvfouram/pi-taskmgr).

![temperature and voltage readout](screenshots/details.png)

## Features

- Shows the **CPU temperature** (to 0.1 degree) and the **5 V input voltage** from the Pi 5 power chip (to 0.01 V) on the taskbar, next to the clock
- Turns **orange** above 70 C or below 4.85 V, and **red** above 80 C or below 4.65 V
- Click it for the **details panel**: live graphs, lowest and highest voltage, total board power, power-chip temperature, fan speed
- **Under-voltage and throttling** status (now and since boot)
- CPU usage and speed, memory, uptime, and **every power rail** with its voltage and current
- Built as a real wf-panel-pi taskbar widget (compiled on your Pi during install)

![rails](screenshots/rails.png)

## Install

In a terminal on the Pi (as your normal user, not with sudo):

```
git clone https://github.com/wvfouram/pi-sysmon.git && bash pi-sysmon/install.sh
```

Look next to the clock on the taskbar. Click the readout for details.

The voltage reading needs a Raspberry Pi 5 (it comes from `vcgencmd pmic_read_adc`). On other models the temperature still works.

To update later:

```
cd ~/pi-sysmon && git pull && bash install.sh
```

## Uninstall

```
bash pi-sysmon/uninstall.sh
```

## License

Free for personal use. You may install and run it, but not copy, change, share or sell it. See [LICENSE](LICENSE).
