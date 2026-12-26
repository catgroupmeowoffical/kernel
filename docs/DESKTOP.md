# XFCE Desktop Environment (Windows-style on a phone)

A lightweight, Windows 11-inspired **XFCE 4.20** desktop environment running inside a **Kali Linux ARM64** chroot on **Samsung Galaxy S8 (`exynos8895`)** over **TigerVNC** (`1920x1080` virtual framebuffer).

---

## Screenshots

### Clean Desktop (Windows-style Bottom Taskbar & Kali Cyber Dragon)

![XFCE Windows-style Desktop](./img/xfce-desktop.png)

### Active Session (VLC, Window Borders, Tasklist & System Tray)

![XFCE Active Session with VLC](./img/xfce-apps.png)

---

## Component Stack

| Component | Configuration / Package | Notes |
|-----------|-------------------------|-------|
| **Desktop Environment** | **XFCE 4.20** (`xfce4` 4.20.1, `xfce4-panel` 4.20.8) | Running under `Xtigervnc :1` (`1920x1080`) |
| **GTK & Window Theme** | **Kali-Dark** (`kali-themes` 2026.4.4) | Applied to both `xsettings` and `xfwm4` |
| **Icon Theme** | **Flat-Remix-Blue-Dark** | Crisp dark-mode icons across panel & apps |
| **UI & Monospace Fonts** | **Inter** (`Inter 10`), **Fira Code Medium 10** | Packages `fonts-inter`, `fonts-firacode` |
| **Panel Layout** | **1920×47 px** bottom taskbar (Windows 11 dark style) | `xfce4-panel` (`size=46/47`, `p=10` bottom anchor) |
| **App Launcher** | **Whisker Menu** (`xfce4-whiskermenu-plugin`) | Styled with `kali-menu` icon + pinned launchers |
| **Wallpaper** | **Kali Cyber Dragon** | `/root/.local/share/backgrounds/kali_cyber_dragon.png` |
| **Display Server** | **TigerVNC** (`tigervnc-standalone-server` 1.16.2) | Headless X11 session on `:1` (`rfbport 5901`) |

---

## Reproduce Guide

### 1. Install Required Packages

Install the base XFCE 4.20 desktop, minimal goodies/plugins, Kali themes, fonts, and TigerVNC inside the ARM64 Kali chroot:

```bash
apt update
apt install -y \
  xfce4 \
  xfce4-whiskermenu-plugin \
  xfce4-notifyd \
  xfce4-power-manager-plugins \
  xfce4-terminal \
  thunar \
  mousepad \
  kali-themes \
  fonts-inter \
  fonts-firacode \
  tigervnc-standalone-server \
  dbus-x11
```

> **Note:** You can optionally install `xfce4-goodies` (or pick only the plugins above for a minimal footprint without extra applets).

### 2. Configure Bottom Panel (`xfconf-query`)

Set up a single full-width bottom panel (`p=10` bottom anchor, height `47` px) with Whisker Menu, pinned app launchers, icon-only flat tasklist, expanding spacer, system tray, power/notification plugins, and digital clock:

```bash
export DISPLAY=:1

# Define single panel #1
xfconf-query -c xfce4-panel -p /panels -n -t int -s 1 -a

# Bottom anchor (p=10), full 100% width, Windows-style height (46-47 px)
xfconf-query -c xfce4-panel -p /panels/panel-1/mode -n -t int -s 0
xfconf-query -c xfce4-panel -p /panels/panel-1/position -n -t string -s "p=10;x=0;y=1071"
xfconf-query -c xfce4-panel -p /panels/panel-1/position-locked -n -t bool -s true
xfconf-query -c xfce4-panel -p /panels/panel-1/length -n -t double -s 100
xfconf-query -c xfce4-panel -p /panels/panel-1/size -n -t int -s 47
xfconf-query -c xfce4-panel -p /panels/panel-1/autohide-behavior -n -t int -s 0

# Ordered plugin IDs: Whisker -> Launchers -> Tasklist -> Expanding Spacer -> Tray/Power/Notify -> Clock
xfconf-query -c xfce4-panel -p /panels/panel-1/plugin-ids -n \
  -t int -s 1 -t int -s 2 -t int -s 3 -t int -s 4 -t int -s 5 \
  -t int -s 6 -t int -s 7 -t int -s 8 -t int -s 9 -t int -s 10 \
  -t int -s 12 -t int -s 13 -t int -s 14 -t int -s 11

# Whisker menu & pinned launchers
xfconf-query -c xfce4-panel -p /plugins/plugin-1 -n -t string -s whiskermenu
xfconf-query -c xfce4-panel -p /plugins/plugin-1/button-icon -n -t string -s kali-menu

# Icon-only flat tasklist (Windows 11 taskbar behavior)
xfconf-query -c xfce4-panel -p /plugins/plugin-9 -n -t string -s tasklist
xfconf-query -c xfce4-panel -p /plugins/plugin-9/flat-buttons -n -t bool -s true
xfconf-query -c xfce4-panel -p /plugins/plugin-9/grouping -n -t int -s 1
xfconf-query -c xfce4-panel -p /plugins/plugin-9/show-labels -n -t bool -s false
xfconf-query -c xfce4-panel -p /plugins/plugin-9/show-handle -n -t bool -s false

# Expanding transparent separator + right-aligned tray & clock
xfconf-query -c xfce4-panel -p /plugins/plugin-10 -n -t string -s separator
xfconf-query -c xfce4-panel -p /plugins/plugin-10/expand -n -t bool -s true
xfconf-query -c xfce4-panel -p /plugins/plugin-10/style -n -t int -s 0
xfconf-query -c xfce4-panel -p /plugins/plugin-12 -n -t string -s systray
xfconf-query -c xfce4-panel -p /plugins/plugin-13 -n -t string -s power-manager-plugin
xfconf-query -c xfce4-panel -p /plugins/plugin-14 -n -t string -s notification-plugin
xfconf-query -c xfce4-panel -p /plugins/plugin-11 -n -t string -s clock
xfconf-query -c xfce4-panel -p /plugins/plugin-11/digital-format -n -t string -s "%H:%M"

# Restart panel to apply layout
xfce4-panel -r
```

### 3. Theme, Icons, Fonts & Window Manager (`xsettings` / `xfwm4`)

Apply **Kali-Dark**, **Flat-Remix-Blue-Dark**, **Inter / Fira Code**, and disable compositing for responsive VNC rendering:

```bash
export DISPLAY=:1

# GTK theme, icons, and fonts
xfconf-query -c xsettings -p /Net/ThemeName -n -t string -s "Kali-Dark"
xfconf-query -c xsettings -p /Net/IconThemeName -n -t string -s "Flat-Remix-Blue-Dark"
xfconf-query -c xsettings -p /Gtk/FontName -n -t string -s "Inter 10"
xfconf-query -c xsettings -p /Net/FontName -n -t string -s "Inter 10"
xfconf-query -c xsettings -p /Gtk/MonospaceFontName -n -t string -s "Fira Code Medium 10"
xfconf-query -c xsettings -p /Gtk/CursorThemeName -n -t string -s "Adwaita"
xfconf-query -c xsettings -p /Gtk/CursorThemeSize -n -t int -s 24
xfconf-query -c xsettings -p /Xfce/SyncThemes -n -t bool -s true

# Window manager theme & VNC optimization
xfconf-query -c xfwm4 -p /general/theme -n -t string -s "Kali-Dark"
xfconf-query -c xfwm4 -p /general/button_layout -n -t string -s "O|HMC"
xfconf-query -c xfwm4 -p /general/use_compositing -n -t bool -s false
```

### 4. Set the Cyber Dragon Wallpaper

```bash
export DISPLAY=:1
WALLPAPER="/root/.local/share/backgrounds/kali_cyber_dragon.png"

xfconf-query -c xfce4-desktop -p /backdrop/screen0/monitorVNC-0/workspace0/last-image -n -t string -s "$WALLPAPER"
xfconf-query -c xfce4-desktop -p /backdrop/screen0/monitorVNC-0/workspace0/image-style -n -t int -s 5
xfconf-query -c xfce4-desktop -p /backdrop/screen0/monitor0/workspace0/last-image -n -t string -s "$WALLPAPER"
xfconf-query -c xfce4-desktop -p /backdrop/screen0/monitor0/workspace0/image-style -n -t int -s 5

xfdesktop --reload
```

---

## Autostart (`start-xfce`)

Inside the phone's Linux environment, `/usr/local/bin/start-xfce` handles starting and supervising the XFCE session on display `:1`:

```sh
#!/bin/sh
export DISPLAY=:1
pkill -f xfce4-session 2>/dev/null; pkill -f xfwm4 2>/dev/null; pkill -f xfce4-panel 2>/dev/null
sleep 1
setsid nohup dbus-launch --exit-with-session startxfce4 > /tmp/xfce.log 2>&1 &
sleep 8
ps aux | grep -E "xfwm4|xfce4-panel" | grep -v grep | wc -l | xargs echo "XFCE processes:"
```

What `start-xfce` does:
1. Binds `DISPLAY=:1` (matching `Xtigervnc :1 -SecurityTypes None -rfbport 5901`).
2. Cleans up stale `xfce4-session`, `xfwm4`, and `xfce4-panel` processes before relaunching.
3. Starts a fresh D-Bus session via `dbus-launch --exit-with-session startxfce4` detached from the shell (`setsid nohup`).
4. Runs a lightweight background watchdog after 15 seconds (reading `DBUS_SESSION_BUS_ADDRESS` from `xfce4-session`) to respawn `xfce4-panel` or `xfdesktop` if either failed to stay alive during VNC initialization.

---

## Known Limitations

- **No compositing:** `xfwm4` compositing is explicitly disabled (`use_compositing = false`) because software-composited shadows/transparency cause heavy VNC frame lag and redraw stalls.
- **Software rendering only:** Inside X11 / TigerVNC, all desktop and app rendering runs on CPU (`pixman` / `llvmpipe`). The Exynos 8895 **Mali-G71** userspace GPU blob works only under **Wayland/Weston**, not X11/VNC.
- **No audio output:** No active PipeWire/PulseAudio sound server or Android audio bridge is running inside the VNC chroot session, so media players (e.g., VLC) run muted / without audio sinks.
