# CatGroupMeow Kernel — Samsung Galaxy S8 (Exynos 8895)

<div align="center">

![Version](https://img.shields.io/badge/version-4.4.302--catgroupmeow--v3.7.12-blue?style=for-the-badge)
![Arch](https://img.shields.io/badge/arch-arm64%20(exynos8895)-orange?style=for-the-badge)
![GPU](https://img.shields.io/badge/GPU-Mali--G71%20r16p0-purple?style=for-the-badge)
![License](https://img.shields.io/badge/license-GPLv2-green?style=for-the-badge)

**Custom Linux 4.4.302 LTS kernel source tree for Samsung Galaxy S8 (`SM-G950F` / `dreamlte`, Exynos 8895) with BakaSU (KernelSU), hardened USB HID Gadget, WireGuard, NetHunter support, and Mali-G71 graphics.**

</div>

---

## Overview

`catgroupmeowofficial/kernel` contains the **full, buildable Linux 4.4.302 kernel source tree** with all CatGroupMeow fixes applied for **CatGroupMeow Kernel `4.4.302-catgroupmeow-v3.7.12`** (referred to as **`v3.7.12`** for short), along with the exact active `.config`, standalone unified patch diffs, and documentation.

- **Running kernel string (`uname -a`):** `Linux kali 4.4.302-catgroupmeow-v3.7.12 #15 SMP PREEMPT Thu Dec 24 17:05:04 UTC 2026 aarch64 GNU/Linux`
- **Compiler:** `gcc version 8.4.0 (Ubuntu/Linaro 8.4.0-3ubuntu1)` (built in Docker container `root@13b8243f5762`)
- **Hardware:** Samsung Galaxy S8 (`SM-G950F` / `dreamlte`), Exynos 8895 (`arm64`), ARM Mali-G71 MP20 (`b_r16p0`)

> **Version naming:** `4.4.302` is the upstream Linux LTS base; `-catgroupmeow-v3.7.12` is our custom `CONFIG_LOCALVERSION` suffix (not an upstream 3.7.x kernel). See [`docs/VERSIONING.md`](docs/VERSIONING.md).

---

## Repository Layout

| Path | Description |
| --- | --- |
| `README.md` | Project overview, config highlights, downloads, and compatibility matrix |
| `COPYING` | GNU General Public License v2 (GPLv2) |
| `SECURITY.md` | Vulnerability disclosure policy and supported versions |
| `CONTRIBUTING.md` | Pull request contribution guidelines |
| `.gitignore` | Excludes kernel build artifacts (`*.o`, `*.ko`, `Image`, `zImage`, `out/`, etc.) |
| `kernel/` (top-level source dirs) | **Full Linux 4.4.302 kernel source tree at the repo root (standard layout)** with CGM fixes, BakaSU (`drivers/kernelsu/`), WireGuard (`net/wireguard/`), Android firmware paths, and Mali-G71 (`drivers/gpu/arm/b_r16p0`) |
| `Makefile`, `arch/`, `drivers/`, `net/`, … | Top-level kernel build entry point and source directories |
| `config-4.4.302-catgroupmeow-v3.7.12` | Exact active kernel `.config` extracted from `/proc/config.gz` (lines `5541–11248`, verified byte-for-byte identical to the build server's `out/.config`) |
| `config-4.4.302-catgroupmeow-v3.7.13` | Kernel config for the v3.7.13 release (derived from the verified v3.7.12 config, `CONFIG_LOCALVERSION` bumped) |
| `patches/` | Standalone unified diffs of our CGM kernel fixes (`f_hid`, `configfs`, `jump_label_init`, ramoops panic fixes, `fimc-is2` camera oops fix, BakaSU manual hooks) |
| `docs/BUILD.md` | Complete build, packaging, and patch reference guide |
| `docs/FLASHING.md` | Step-by-step TWRP flashing, backup, and rollback guide |
| `docs/SECURITY-CONFIG.md` | Live security configuration audit (`CONFIG_*` and `sysctl`) |
| `docs/VERSIONING.md` | Explanation of `4.4.302-catgroupmeow-v3.7.12` naming |

---

## What's Included

**Repository layout:** kernel sources live **directly at the repo root** (standard kernel-repository layout — top-level `Makefile`, `arch/`, `drivers/`, `fs/`, `net/`, etc.); there is no nested `kernel/` subdirectory anymore. Build from the repo root:

```bash
make O=out ARCH=arm64 cgm8895-v34_defconfig
make O=out ARCH=arm64 -j$(nproc)
```

Real fixes and integrations inside the source tree verified against the build tree (`build-v373/src`) and release build log (`#15 SMP PREEMPT`):

- **BakaSU / KernelSU (Manual Hooks):** Integrated under `drivers/kernelsu/` (version `v1.0.0-8d233f71`, code `35341`) with multi-manager support (`KernelSU Official`, `KOWSU`, `BakaSU`) and manual syscall hooks in `fs/exec.c` and `fs/stat.c` (`CONFIG_KSU=y`, `CONFIG_KSU_MANUAL_HOOK=y`).
- **Hardened USB HID Gadget (`CGM-v38`, `v41`, `v48`, `v49`, `v49b`, `v50`):** Churn-safe unbind/rebind lifecycle in `drivers/usb/gadget/function/f_hid.c` (eliminates UAF/double-free panics), upstream 5.10 `req->status` & leak fixes, descriptor NUL-padding trim, and proper host `SET_PROTOCOL`/`GET_PROTOCOL` (boot/report) handling.
- **USB ConfigFS HID Persistence (`CGM-v43`, `v44`):** Keeps HID functions bound first and prevents Android framework USB-set updates from stranding `hid.0`/`hid.1` without endpoints *(note: `configfs.c` includes the `18:06 UTC` edit made immediately after build `#16`)*.
- **Restored `jump_label_init()` (`CGM-v42`):** Restores missing early init call in `init/main.c` to prevent `STATIC_KEY_CHECK_USE()` warnings on every `static_key` user.
- **Ramoops Panic Trace Preservation (`CGM-v45`, `v46`):** Suppresses verbose `sec_debug_dump_cpu_stat()` and idle per-CPU stop stack dumps during panics so the real Oops/Call trace fits inside the 27 KB ramoops buffer.
- **Exynos Camera `VIDIOC_QUERYCAP` Crash Fix (`CGM-v47`):** Fixes invalid `video_drvdata()` pointer cast across `fimc-is-video-{vra,isp,dis,scc,scp}.c` that triggered kernel panics on camera enumeration (e.g., Firefox startup).
- **Android Firmware Paths:** `drivers/base/firmware_class.c` searches `/vendor/firmware`, `/odm/firmware`, and standard Android partitions.
- **Built-in WireGuard:** `net/wireguard/` compiled directly into the kernel (`CONFIG_WIREGUARD=y`).
- **NetHunter Hardware Drivers:** Built-in USB Wi-Fi monitor/injection adapters (`RTL8187`, `ATH9K_HTC`, `RT2800USB`, `MT7601U`, `R8188EU`), USB serial adapters (`FTDI_SIO`, `CH341`, `CP210X`, `PL2303`), and SocketCAN (`CAN_RAW`, `CAN_SLCAN`, `CAN_VCAN`, USB CAN dongles).
- **Mali-G71 Midgard Driver:** Exynos 8895 `b_r16p0` driver (`CONFIG_MALI_MIDGARD=y`, `CONFIG_MALI_TMIX_R16P0=y`) for hardware GPU support.

---

## Kernel Config Highlights

Extracted from the **active** `4.4.302` block of `/proc/config.gz` (lines `5541–11248`, saved at [`config-4.4.302-catgroupmeow-v3.7.12`](config-4.4.302-catgroupmeow-v3.7.12)):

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

## Companion HID KernelSU Module (`s8hid`)

Our **own** HID KernelSU module has been moved to its own dedicated repository:

- **Repository:** [**`catgroupmeowofficial/s8hid`**](https://github.com/catgroupmeowofficial/s8hid)
- **Latest Release:** [**`s8hid-v4.4`**](https://github.com/catgroupmeowofficial/s8hid/releases/tag/s8hid-v4.4) (`s8hid-v4.4.zip`)
- **Features:** USB HID keyboard (`/dev/hidg0`) + mouse (`/dev/hidg1`), 10s auto-recovery watchdog with PID rotation, NetHunter chroot bridge, CLI helpers, and WebUI panel
- **Install:** `ksud module install /sdcard/Download/s8hid-v4.4.zip`

---

## Build (Quick Start)

Full step-by-step instructions (dependencies, GCC 8.4 toolchain details, packaging, and patch list) are in [`docs/BUILD.md`](docs/BUILD.md) (avoid GCC 12+ without extra `KCFLAGS` overrides).

```bash
git clone --depth 1 https://github.com/catgroupmeowofficial/kernel.git
cd kernel
mkdir -p out && cp config-4.4.302-catgroupmeow-v3.7.12 out/.config

export ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu-
make O=out ARCH=arm64 olddefconfig && make O=out ARCH=arm64 -j$(nproc)
# Output: out/arch/arm64/boot/Image
```

---

## Supported Devices & Android

| Device | Model / Codename | SoC / GPU | Status |
| --- | --- | --- | --- |
| **Samsung Galaxy S8** | `SM-G950F` (`dreamlte`) | Exynos 8895 (`arm64`) / Mali-G71 MP20 (`b_r16p0`) | **Supported (Primary Target)** |
| **Samsung Galaxy S8+ / Qualcomm S8** | `dream2lte` / `SM-G950U/W/0` | Exynos 8895 / Snapdragon 835 | Not targeted |

| Android Version | Status | Notes |
| --- | --- | --- |
| **Android 7 / 8 / 9** | Yes | Native Exynos 8895 / Samsung Pie (`p`) era kernel base |
| **Android 10 – 13 (GSI / Custom)** | Ports | Community GSI / LineageOS ports (`binder` / `hwbinder` / `vndbinder` enabled) |
| **Android 14 (Custom)** | **Active target** | Reference build (`4.4.302-catgroupmeow-v3.7.12`, SDK 34, Mali-G71 r16p0) |

---

## Flashing (TWRP)

Flash **`installer-twrp-anykernel3.zip`** from the [v3.7.12 release](https://github.com/catgroupmeowofficial/kernel/releases/tag/v3.7.12) via TWRP. AnyKernel3 writes the kernel `Image` into the `boot` partition (`do.modules=0`, no modules, DTB left untouched).

> **Always take a TWRP `Boot` backup before flashing** — that backup is the one-step rollback.

Full step-by-step guide (TWRP entry, install, rollback, Android support matrix, troubleshooting): **[`docs/FLASHING.md`](docs/FLASHING.md)**

```bash
uname -a
# Linux ... 4.4.302-catgroupmeow-v3.7.12 #15 SMP PREEMPT Thu Dec 24 17:05:04 UTC 2026 aarch64 GNU/Linux
```

---

## Downloads

| Repository / Release | Asset | Description |
| --- | --- | --- |
| [**`kernel` / `v3.7.12`**](https://github.com/catgroupmeowofficial/kernel/releases/tag/v3.7.12) | `installer-twrp-anykernel3.zip` | AnyKernel3 TWRP installer (kernel `Image`, `#15` build — identical to the running kernel) |
| [**`kernel` / `v3.7.12`**](https://github.com/catgroupmeowofficial/kernel/releases/tag/v3.7.12) | `config-4.4.302-catgroupmeow-v3.7.12` | Exact active kernel `.config` extracted from `/proc/config.gz` |
| [**`s8hid` / `s8hid-v4.4`**](https://github.com/catgroupmeowofficial/s8hid/releases/tag/s8hid-v4.4) | `s8hid-v4.4.zip` | Our own `s8hid v4.4` KernelSU HID Keyboard+Mouse module |

---

## Credits

- **Samsung Electronics** — Exynos 8895 (`dreamlte`) kernel source drop
- **ARM Ltd.** — Mali-G71 (Midgard `b_r16p0`) GPU driver in `drivers/gpu/arm/b_r16p0`
- **Jason A. Donenfeld** — [WireGuard](https://www.wireguard.com/) (`net/wireguard`)
- **weishu & KernelSU / BakaSU contributors** — root solution (`drivers/kernelsu`)
- **osm0sis (Chris Renshaw)** — [AnyKernel3](https://github.com/osm0sis/AnyKernel3) installer scripts; its `LICENSE` and `README-AK3.md` are retained inside the installer zip
- **topjohnwu** — `magiskboot` boot-image utility bundled with AnyKernel3 (GPLv3+ per AnyKernel3 `LICENSE`; AK3's `boot.img` unpack/repack engine, **not** Magisk root; other AK3 tools retain their upstream licenses: `busybox` GPLv2, `lptools_static`/`fec`/`snapshotupdater_static` Apache-2.0, `httools_static` MIT)
- **mur44ev / postmarketOS** — Samsung S8 (hero/dream) GPU & device patches

---

## License

This project is licensed under the **GNU General Public License v2.0 (GPLv2)** — see [`COPYING`](COPYING) for the full text.

> **Device firmware note:** the tree contains device firmware binaries under `fw/` (touch, Wi-Fi, DVFS). These are part of the original Samsung Exynos 8895 source release, are **not** covered by the kernel's GPLv2, and remain the property of their respective owners.
