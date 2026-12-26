# CatGroupMeow Kernel — Samsung Galaxy S8 (Exynos 8895)

<div align="center">

![Version](https://img.shields.io/badge/version-4.4.302--catgroupmeow--v3.7.12-blue?style=for-the-badge)
![Arch](https://img.shields.io/badge/arch-arm64%20(exynos8895)-orange?style=for-the-badge)
![GPU](https://img.shields.io/badge/GPU-Mali--G71%20r16p0-purple?style=for-the-badge)
![License](https://img.shields.io/badge/license-GPLv2-green?style=for-the-badge)

**Custom Linux 4.4.302 LTS kernel for Samsung Galaxy S8 (`SM-G950F` / `dreamlte`, Exynos 8895) with BakaSU (KernelSU), hardened USB HID Gadget, WireGuard, NetHunter support, and Mali-G71 graphics for KDE/XFCE chroot.**

</div>

---

## Overview

`catgroupmeowoffical/kernel` hosts the kernel configuration, patch series, companion HID KernelSU module, and build documentation for **CatGroupMeow Kernel `4.4.302-catgroupmeow-v3.7.12`** (often called **`v3.7.12`** for short).

Because the full uncompressed kernel source tree is **~717 MB** (excluding `.git` metadata and backup directories), it is distributed as a compressed `.tar.xz` archive in [**GitHub Releases (`v3.7.12`)**](https://github.com/catgroupmeowoffical/kernel/releases/tag/v3.7.12) rather than committed raw into git, keeping `git clone` fast and lightweight.

- **Running kernel string (`uname -a`):** `Linux kali 4.4.302-catgroupmeow-v3.7.12 #15 SMP PREEMPT Thu Dec 24 17:05:04 UTC 2026 aarch64 GNU/Linux`
- **Compiler:** `gcc version 8.4.0 (Ubuntu/Linaro 8.4.0-3ubuntu1)` (built in Docker container `root@13b8243f5762`)
- **Hardware:** Samsung Galaxy S8 (`SM-G950F` / `dreamlte`), Exynos 8895 (`arm64`), ARM Mali-G71 MP20 (`b_r16p0`)
- **Linux desktop environment:** Kali NetHunter chroot running XFCE4 with GPU/desktop tooling — see [`docs/DESKTOP.md`](docs/DESKTOP.md)

> **Version naming:** `4.4.302` is the upstream Linux LTS base; `-catgroupmeow-v3.7.12` is our custom `CONFIG_LOCALVERSION` suffix (not an upstream 3.7.x kernel). See [`docs/VERSIONING.md`](docs/VERSIONING.md).

---

## Repository Layout

| Path | Description |
| --- | --- |
| `README.md` | Project overview, config highlights, downloads, and compatibility matrix |
| `LICENSE` | GNU General Public License v2 (GPLv2) |
| `SECURITY.md` | Vulnerability disclosure policy and supported versions |
| `.gitignore` | Excludes kernel build artifacts (`*.o`, `*.ko`, `Image`, `zImage`, `out/`, etc.) |
| `kernel/config-4.4.302-catgroupmeow-v3.7.12` | Exact active kernel `.config` extracted from `/proc/config.gz` (lines `5541–11248`, verified byte-for-byte identical to the build server's `out/.config`) |
| `kernel/patches/` | Unified diffs of our CGM kernel fixes (`f_hid`, `configfs`, `jump_label_init`, ramoops panic fixes, `fimc-is2` camera oops fix, BakaSU manual hooks) |
| `module/` | Source of **our own** companion HID KernelSU module (`s8hid v4.4` — USB HID Keyboard + Mouse + NetHunter bridge + WebUI) |
| `docs/BUILD.md` | Complete build, packaging, flashing, and patch reference guide |
| `docs/DESKTOP.md` | XFCE desktop chroot setup & screenshots (`docs/img/`) |
| `docs/SECURITY-CONFIG.md` | Live security configuration audit (`CONFIG_*` and `sysctl`) |
| `docs/VERSIONING.md` | Explanation of `4.4.302-catgroupmeow-v3.7.12` naming |

---

## What's Included

Real fixes and integrations verified in the build tree (`build-v373/src`) and release build log (`#15 SMP PREEMPT`):

- **BakaSU / KernelSU (Manual Hooks):** Integrated under `drivers/kernelsu/` (version `v1.0.0-8d233f71`, code `35341`) with multi-manager support (`KernelSU Official`, `KOWSU`, `BakaSU`) and manual syscall hooks in `fs/exec.c` and `fs/stat.c` (`CONFIG_KSU=y`, `CONFIG_KSU_MANUAL_HOOK=y`).
- **Hardened USB HID Gadget (`CGM-v38`, `v41`, `v48`, `v49`, `v49b`, `v50`):** Churn-safe unbind/rebind lifecycle in `drivers/usb/gadget/function/f_hid.c` (eliminates UAF/double-free panics), upstream 5.10 `req->status` & leak fixes, descriptor NUL-padding trim, and proper host `SET_PROTOCOL`/`GET_PROTOCOL` (boot/report) handling.
- **USB ConfigFS HID Persistence (`CGM-v43`, `v44`):** Keeps HID functions bound first and prevents Android framework USB-set updates from stranding `hid.0`/`hid.1` without endpoints *(note: `configfs.c` in the source tarball includes the `18:06 UTC` edit made immediately after build `#16`)*.
- **Restored `jump_label_init()` (`CGM-v42`):** Restores missing early init call in `init/main.c` to prevent `STATIC_KEY_CHECK_USE()` warnings on every `static_key` user.
- **Ramoops Panic Trace Preservation (`CGM-v45`, `v46`):** Suppresses verbose `sec_debug_dump_cpu_stat()` and idle per-CPU stop stack dumps during panics so the real Oops/Call trace fits inside the 27 KB ramoops buffer.
- **Exynos Camera `VIDIOC_QUERYCAP` Crash Fix (`CGM-v47`):** Fixes invalid `video_drvdata()` pointer cast across `fimc-is-video-{vra,isp,dis,scc,scp}.c` that triggered kernel panics on camera enumeration (e.g., Firefox startup).
- **Android Firmware Paths:** `drivers/base/firmware_class.c` searches `/vendor/firmware`, `/odm/firmware`, and standard Android partitions.
- **Built-in WireGuard:** `net/wireguard/` compiled directly into the kernel (`CONFIG_WIREGUARD=y`).
- **NetHunter Hardware Drivers:** Built-in USB Wi-Fi monitor/injection adapters (`RTL8187`, `ATH9K_HTC`, `RT2800USB`, `MT7601U`, `R8188EU`), USB serial adapters (`FTDI_SIO`, `CH341`, `CP210X`, `PL2303`), and SocketCAN (`CAN_RAW`, `CAN_SLCAN`, `CAN_VCAN`, USB CAN dongles).
- **Mali-G71 Midgard Driver:** Exynos 8895 `b_r16p0` driver (`CONFIG_MALI_MIDGARD=y`, `CONFIG_MALI_TMIX_R16P0=y`) for hardware GPU support.

---

## Kernel Config Highlights

Extracted from the **active** `4.4.302` block of `/proc/config.gz` (lines `5541–11248`, saved at [`kernel/config-4.4.302-catgroupmeow-v3.7.12`](kernel/config-4.4.302-catgroupmeow-v3.7.12)):

| Category | Config Flag | Value | Notes |
| --- | --- | --- | --- |
| **Version** | `CONFIG_LOCALVERSION` | `"-catgroupmeow-v3.7.12"` | `CONFIG_LOCALVERSION_AUTO` is disabled |
| **HID Gadget** | `CONFIG_USB_CONFIGFS` | `y` | ConfigFS USB gadget framework |
| **HID Gadget** | `CONFIG_USB_CONFIGFS_F_HID` | `y` | Exposes `/dev/hidg0` (keyboard) & `/dev/hidg1` (mouse) |
| **HID Gadget** | `CONFIG_USB_F_HID` | `y` | Built-in HID gadget function driver |
| **HID / Input** | `CONFIG_HID`, `CONFIG_HIDRAW`, `CONFIG_UHID` | `y` | Host HID, raw HID, and userspace HID |
| **Android IPC** | `CONFIG_ANDROID_BINDER_IPC` | `y` | `binder,hwbinder,vndbinder` |
| **Android IPC** | `CONFIG_ASHMEM` | `y` | Anonymous shared memory |
| **Root** | `CONFIG_KSU` | `y` | BakaSU / KernelSU with `CONFIG_KSU_MANUAL_HOOK=y` |
| **Networking** | `CONFIG_WIREGUARD`, `CONFIG_TUN` | `y` | Native VPN & tunnel support |
| **Networking** | `CONFIG_NF_NAT`, `CONFIG_IP_NF_TARGET_MASQUERADE`, `CONFIG_IP6_NF_TARGET_MASQUERADE` | `y` | IPv4/IPv6 NAT & masquerading |
| **Networking** | `CONFIG_TCP_CONG_CUBIC` | `y` | Available (`CONFIG_DEFAULT_TCP_CONG="bic"` in running config) |
| **Wi-Fi / USB** | `CONFIG_RTL8187`, `CONFIG_ATH9K_HTC`, `CONFIG_RT2800USB`, `CONFIG_MT7601U`, `CONFIG_R8188EU` | `y` | External USB Wi-Fi dongles |
| **USB Serial** | `CONFIG_USB_SERIAL_FTDI_SIO`, `CONFIG_USB_SERIAL_CH341`, `CONFIG_USB_SERIAL_CP210X`, `CONFIG_USB_SERIAL_PL2303` | `y` | Hardware UART/serial adapters |
| **CAN Bus** | `CONFIG_CAN`, `CONFIG_CAN_RAW`, `CONFIG_CAN_SLCAN`, `CONFIG_CAN_VCAN` | `y` | SocketCAN & automotive research |
| **USB Extras** | `CONFIG_USB_CONFIGFS_F_UAC1`, `F_UAC2`, `F_MIDI`, `F_UVC`, `MASS_STORAGE` | `y` | Audio, MIDI, webcam, mass storage gadgets |
| **GPU** | `CONFIG_MALI_MIDGARD`, `CONFIG_MALI_TMIX_R16P0` | `y` | Mali-G71 r16p0 driver |
| **Chroot / FS** | `CONFIG_NAMESPACES`, `CONFIG_CGROUPS`, `CONFIG_OVERLAY_FS`, `CONFIG_DEVTMPFS` | `y` | Container & chroot support (`EXT4`, `F2FS`) |
| **Debug** | `CONFIG_DEBUG_INFO`, `CONFIG_KSU_DEBUG`, `CONFIG_WIREGUARD_DEBUG` | `not set` | Disabled in release build |

For the security hardening audit (`CC_STACKPROTECTOR_STRONG`, `UNMAP_KERNEL_AT_EL0`, `sysctl`, etc.), see [`docs/SECURITY-CONFIG.md`](docs/SECURITY-CONFIG.md).

---

## HID KernelSU Module (`s8hid v4.4`)

Our **own** companion KernelSU/Magisk module lives in [`module/`](module/) (author: `catgroupmeow`, module ID: `s8hid`, version `v4.4` / `versionCode=45`).

- **Dual HID Device:** USB HID keyboard (`/dev/hidg0`) + USB HID mouse (`/dev/hidg1`)
- **Auto-Recovery Watchdog:** Host probe every 10s with automatic USB rebind and PID rotation to bypass Windows HID descriptor caching
- **USB Rebuilder:** Cleanly reconstructs composite USB config (`hid` + `adb`)
- **Chroot Integration & WebUI:** Mouse control CLI (`mouse.sh move|click|wheel`), NetHunter chroot bridge (`nhid.sh`), and built-in KernelSU WebUI control panel (`webroot/index.html`)

### Installation

Download the module archive from the [**`hid-module-v1.0` Release**](https://github.com/catgroupmeowoffical/kernel/releases/tag/hid-module-v1.0) and install via `ksud`:

```bash
ksud module install /sdcard/Download/hid-module-v1.0.zip
```

Reboot after installation, then open the module WebUI from KernelSU Manager.

---

## Build (Quick Start)

Full step-by-step instructions (dependencies, packaging, flashing, and patch list) are in [`docs/BUILD.md`](docs/BUILD.md).

```bash
# 1. Extract the source tarball from Release v3.7.12 and copy our exact running config
tar -xJf linux-4.4.302-catgroupmeow-v3.7.12-src.tar.xz
cd linux-4.4.302-catgroupmeow-v3.7.12
mkdir -p out && cp ../kernel/config-4.4.302-catgroupmeow-v3.7.12 out/.config

# 2. Cross-compile for ARM64
export ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu-
make O=out ARCH=arm64 olddefconfig && make O=out ARCH=arm64 -j$(nproc)
# Output: out/arch/arm64/boot/Image
```

---

## Supported Android Versions

| Android Version | Status | Notes |
| --- | --- | --- |
| **Android 7 / 8 / 9** | Yes | Native Exynos 8895 / Samsung Pie (`p`) era kernel base |
| **Android 10 – 13 (GSI / Custom)** | Ports | Community GSI / LineageOS ports (binder/hwbinder/vndbinder enabled) |
| **Android 14 (Custom)** | **Our Build** | Active target (`4.4.302-catgroupmeow-v3.7.12`, SDK 34, Mali-G71 r16p0) |

---

## Downloads

| Release | Asset | Description |
| --- | --- | --- |
| [**`v3.7.12`**](https://github.com/catgroupmeowoffical/kernel/releases/tag/v3.7.12) | `linux-4.4.302-catgroupmeow-v3.7.12-src.tar.xz` | Full clean Linux 4.4.302 kernel source tree with CGM fixes, BakaSU, WireGuard & Mali-G71 |
| [**`v3.7.12`**](https://github.com/catgroupmeowoffical/kernel/releases/tag/v3.7.12) | `config-4.4.302-catgroupmeow-v3.7.12` | Exact active kernel `.config` extracted from `/proc/config.gz` |
| [**`hid-module-v1.0`**](https://github.com/catgroupmeowoffical/kernel/releases/tag/hid-module-v1.0) | `hid-module-v1.0.zip` | Our own `s8hid v4.4` KernelSU HID Keyboard+Mouse module |

---

## License

This project is licensed under the **GNU General Public License v2.0 (GPLv2)** — see [`LICENSE`](LICENSE) for the full text.
