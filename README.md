# CatGroupMeow Kernel — Samsung Galaxy S8 (Exynos 8895)

<div align="center">

![Version](https://img.shields.io/badge/version-4.4.302--catgroupmeow--v3.9.0--kvm-red?style=for-the-badge)
![Status](https://img.shields.io/badge/status-EXPERIMENTAL-orange?style=for-the-badge)
![Arch](https://img.shields.io/badge/arch-arm64%20(exynos8895)-orange?style=for-the-badge)
![GPU](https://img.shields.io/badge/GPU-Mali--G71%20r16p0-purple?style=for-the-badge)
![License](https://img.shields.io/badge/license-GPLv2-green?style=for-the-badge)

> **EXPERIMENTAL BRANCH (`kvm-v3.9.0`):** Enables `/dev/kvm` on Exynos 8895 via Samsung TrustZone SMC `0xC2000400` (`_vmm_goto_EL2`) backdoor adapted from [sleirsgoevy/exynos-kvm-patch](https://github.com/sleirsgoevy/exynos-kvm-patch). **May reboot or bootloop** depending on bootloader/EL3 firmware; always keep a TWRP `Boot` backup.

**Custom Linux 4.4.302 LTS kernel source tree for Samsung Galaxy S8 (`SM-G950F` / `dreamlte`, Exynos 8895) with BakaSU (KernelSU), experimental EL2/KVM via TrustZone SMC, hardened USB HID Gadget, WireGuard, NetHunter support, Btrfs / NTFS (RO) / USB UAS / KSM / `binfmt_misc`, and Mali-G71 graphics.**

</div>

---

## Overview

`catgroupmeowofficial/kernel` (branch `kvm-v3.9.0`) contains the **experimental KVM-enabled Linux 4.4.302 kernel** for **CatGroupMeow Kernel `4.4.302-catgroupmeow-v3.9.0-kvm`** (referred to as **`v3.9.0-kvm`**).

- **Experimental release string:** `4.4.302-catgroupmeow-v3.9.0-kvm` (stable `main` remains `v3.8.0`)
- **Compiler:** `gcc version 8.4.0 (Ubuntu/Linaro 8.4.0-3ubuntu1)` (built in Docker container `root@13b8243f5762`)
- **Hardware:** Samsung Galaxy S8 (`SM-G950F` / `dreamlte`), Exynos 8895 (`arm64`), ARM Mali-G71 MP20 (`b_r16p0`)

> **Version naming:** `4.4.302` is the upstream Linux LTS base; `-catgroupmeow-v3.8.0` is our custom `CONFIG_LOCALVERSION` suffix (not an upstream 3.8.x kernel). See [`docs/VERSIONING.md`](docs/VERSIONING.md).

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
| `config-4.4.302-catgroupmeow-v3.7.12` | Active kernel `.config` for `v3.7.12` |
| `config-4.4.302-catgroupmeow-v3.7.13` | Kernel `.config` for `v3.7.13` (KVM & SError build) |
| `config-4.4.302-catgroupmeow-v3.8.0` | Active kernel `.config` for `v3.8.0` (Btrfs, NTFS RO, UAS, joydev, KSM, `binfmt_misc`) |
| `config-4.4.302-catgroupmeow-v3.9.0-kvm` | Experimental `v3.9.0-kvm` `.config` (RKP/TIMA disabled, TrustZone EL2/KVM enabled) |
| `patches/` | Standalone unified diffs (`01`–`07` + `08-kvm-trustzone-el2-v390.patch`) |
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
- **Extended Filesystems & Storage (`v3.8.0`):** `CONFIG_BTRFS_FS=y` (+POSIX ACL, `LIBCRC32C=y`), `CONFIG_NTFS_FS=y` (**read-only** in Linux 4.4 — safe mounting without `NTFS_RW`), `CONFIG_F2FS_FS=y`, `CONFIG_SDFAT_USE_FOR_EXFAT=y`, and `CONFIG_USB_UAS=y` (USB Attached SCSI for high-speed external SSDs).
- **Gamepads, USB Ethernet & Memory (`v3.8.0`):** `CONFIG_INPUT_JOYDEV=y` (`/dev/input/jsX`), `CONFIG_JOYSTICK_XPAD=y`, `CONFIG_HID_SONY=y`, `CONFIG_USB_RTL8152=y` (10/100/1000 Mbps; 2.5G RTL8156 not supported in 4.4), ConfigFS USB gadget Ethernet (`NCM`/`ECM`/`ECM_SUBSET`/`EEM`/`RNDIS`), and `CONFIG_KSM=y` (Kernel Samepage Merging).
- **KVM EL1 Diagnostics & Userspace Virtualization Workaround (`v3.8.0`):** `arch/arm/kvm/arm.c` logs exact `CurrentEL`, `__boot_cpu_mode`, and `ID_AA64PFR0_EL1.EL2` reason in `dmesg`; `CONFIG_BINFMT_MISC=y` enabled for transparent `qemu-user` / `box64` execution alongside QEMU TCG (`qemu-system-x86_64`).

---

## Kernel Comparison (`dreamlte` / Exynos 8895)

> Honest comparison against `CatGroupMeow v3.8.0` verified `.config`. For third-party kernels where an exact `.config` was not audited here, unverified entries are marked `Unverified` instead of guessing.

| Feature | CatGroupMeow v3.8.0 | Enhanced | A2N | rahmajulianto | LineageOS 23.2 |
| --- | --- | --- | --- | --- | --- |
| **Linux Base** | `4.4.302` LTS | `4.4.x` (Unverified) | `4.4.x` (Unverified) | `4.4.302` (`arrow-13.1`) | `4.4.302` (AOSP/LOS) |
| **Root (KernelSU / BakaSU)** | **Yes** (`CONFIG_KSU=y`, Manual Hook) | Varies / Unverified | No (Magisk-oriented) | **Yes** (`BakaSU` + `SUSFS`) | No (Stock) |
| **WireGuard** | **Built-in** (`CONFIG_WIREGUARD=y`) | Unverified | Unverified | **Built-in** (`CONFIG_WIREGUARD=y`) | No (Stock) |
| **KVM (`/dev/kvm`)** | **No** (S-Boot/EL3 drops to **EL1**; `BINFMT_MISC` + QEMU TCG/Box64 workaround) | No (S-Boot EL1 limit) | No (S-Boot EL1 limit) | No (`CONFIG_KVM` off; EL1 limit) | No (Stock) |
| **USB HID Gadget (`s8hid`)** | **Hardened** (`f_hid` v38–v50 + ConfigFS persistence) | Basic / Unverified | No | No (`USB_CONFIGFS_F_HID` off) | No |
| **NetHunter Wi-Fi / Serial / CAN** | **Yes** (`RTL8187`, `ATH9K_HTC`, `RT2800USB`, `MT7601U`, `R8188EU`, Serial, CAN) | NetHunter-oriented (Unverified) | No | No | No |
| **USB Gadget Ethernet** | **Yes** (ConfigFS `RNDIS`/`ECM`/`NCM`/`EEM`) | Unverified | Unverified | `RNDIS`/`NCM` (Stock ConfigFS) | `RNDIS`/`NCM` (Stock ConfigFS) |
| **Btrfs / NTFS (RO) / exFAT** | **Btrfs** (`=y`), **NTFS RO** (`=y`), **sdFAT exFAT** (`=y`), **F2FS** (`=y`) | Unverified | Unverified | `F2FS` (`=y`), `sdFAT` (`=y`), no Btrfs/NTFS | `F2FS` (`=y`), `sdFAT` (`=y`), no Btrfs/NTFS |
| **USB UAS (`CONFIG_USB_UAS`)** | **Yes** (`=y`) | Unverified | Unverified | No | No |
| **USB-Ethernet (`r8152`)** | **Yes** (`=y`, 10/100/1000 Mbps; no 2.5G) | Unverified | Unverified | **Yes** (`=y`) | **Yes** (`=y`) |
| **Gamepads (`joydev`/`xpad`/`Sony`)** | **Yes** (`JOYDEV=y`, `XPAD=y`, `HID_SONY=y`) | Unverified | Unverified | `XPAD=y`, `HID_SONY=y`, no `JOYDEV` | `XPAD=y`, `HID_SONY=y`, no `JOYDEV` |
| **KSM (`CONFIG_KSM`)** | **Yes** (`=y`) | Unverified | Unverified | No | No |
| **`binfmt_misc` (QEMU/Box64)** | **Yes** (`=y`) | Unverified | Unverified | No | No |
| **OC / DVFS / ZRAM zstd / SUSFS** | **Roadmap** (`ZRAM` LZO/LZ4 active; no OC/zstd/SUSFS) | Unverified | **Yes** (OC/DVFS focus) | **SUSFS** (`v2.4.0`) | No |

---

## KVM / EL2 Hardware Investigation & Virtualization Workaround

Even though `CONFIG_KVM=y`, `CONFIG_VIRTUALIZATION=y`, `CONFIG_KVM_ARM_VGIC_V3=y`, and `CONFIG_KVM_ARM_HOST=y` are compiled in, `/dev/kvm` **cannot** be registered on retail Samsung Galaxy S8 (`SM-G950F` / `dreamlte`):

1. **On-device EL probe proof:** Running a kernel probe across all 8 cores (`CPU0–CPU3` Cortex-A53 + `CPU4–CPU7` Exynos M2) confirms:
   - `CurrentEL = 1` (`0x4`) on all 8 CPUs
   - `__boot_cpu_mode = { 0xe11, 0xe11 }` (`BOOT_CPU_MODE_EL1`) → `is_hyp_mode_available() == 0`
   - `ID_AA64PFR0_EL1 = 0x2222` (hardware silicon supports EL2/EL3, `hw_el2=2`), **but** Samsung's signed `S-Boot` / EL3 Monitor drops the Linux kernel into **EL1** and locks EL2 behind TrustZone / RKP (`PSCI` method is `smc`, no SMC exists to escalate Non-Secure EL1 back to EL2; issuing `hvc #0` from EL1 triggers an `Undefined Instruction` trap).
2. **Exact failure path:** `kvm_arch_init()` (`arch/arm/kvm/arm.c`) fails `is_hyp_mode_available()` and returns `-ENODEV` before `misc_register(&kvm_dev)` in `virt/kvm/kvm_main.c`. `/sys/module/kvm/parameters/` exists because `KVM=y` is built-in, while `/dev/kvm` and `/proc/misc` entry `kvm` are absent. Starting with `v3.8.0`, `kvm_arch_init()` logs `CurrentEL`, `boot_cpu_mode`, and `hw_el2` directly to `dmesg`.

### Practical Workaround (Userspace Virtualization without KVM)

With `CONFIG_BINFMT_MISC=y`, `CONFIG_TUN=y`, and `CONFIG_BRIDGE=y` enabled in `v3.8.0`, you can run foreign-architecture binaries and full VMs in Kali chroot without KVM:

```bash
# Inside Kali arm64 chroot (after flashing v3.8.0):
sudo apt update && sudo apt install -y qemu-system-x86 qemu-user qemu-user-binfmt box64

# 1) Full x86_64 VM via QEMU TCG (no -enable-kvm):
qemu-system-x86_64 -machine pc -cpu qemu64 -m 1024 -smp 2 -nographic -hda alpine.qcow2

# 2) Transparent x86_64 Linux binaries via binfmt_misc + Box64 / qemu-x86_64-static:
mount -t binfmt_misc none /proc/sys/fs/binfmt_misc 2>/dev/null || true
box64 ./your-x86_64-binary
```

---

## Kernel Config Highlights

Active `v3.8.0` configuration ([`config-4.4.302-catgroupmeow-v3.8.0`](config-4.4.302-catgroupmeow-v3.8.0)):

| Category | Config Flag | Value | Notes |
| --- | --- | --- | --- |
| **Version** | `CONFIG_LOCALVERSION` | `"-catgroupmeow-v3.8.0"` | `CONFIG_LOCALVERSION_AUTO` is disabled |
| **HID Gadget** | `CONFIG_USB_CONFIGFS`, `CONFIG_USB_CONFIGFS_F_HID`, `CONFIG_USB_F_HID` | `y` | Exposes `/dev/hidg0` (keyboard) & `/dev/hidg1` (mouse) |
| **USB Gadget ETH** | `CONFIG_USB_CONFIGFS_RNDIS`, `ECM`, `ECM_SUBSET`, `EEM`, `NCM` | `y` | ConfigFS USB Ethernet (`USB_ETH` legacy off to avoid UDC conflict) |
| **HID / Gamepads** | `CONFIG_HID`, `CONFIG_HIDRAW`, `CONFIG_UHID`, `CONFIG_INPUT_JOYDEV`, `CONFIG_JOYSTICK_XPAD`, `CONFIG_HID_SONY` | `y` | Host HID, `/dev/input/jsX`, Xbox & Sony controllers |
| **Android IPC** | `CONFIG_ANDROID_BINDER_IPC`, `CONFIG_ASHMEM` | `y` | `binder,hwbinder,vndbinder` + ashmem |
| **Root** | `CONFIG_KSU`, `CONFIG_KSU_MANUAL_HOOK` | `y` | BakaSU / KernelSU manual hooks |
| **Networking** | `CONFIG_WIREGUARD`, `CONFIG_TUN`, `CONFIG_BRIDGE`, `CONFIG_NF_NAT` | `y` | Native VPN, bridge & IPv4/IPv6 NAT (`DEFAULT_TCP_CONG="bic"`, `CUBIC=y`) |
| **USB Host** | `CONFIG_USB_UAS`, `CONFIG_USB_RTL8152` | `y` | UAS fast USB storage + RTL8152/8153 10/100/1000 Mbps Ethernet (no 2.5G) |
| **Wi-Fi / Serial / CAN** | `CONFIG_RTL8187`, `ATH9K_HTC`, `RT2800USB`, `MT7601U`, `FTDI_SIO`, `CH341`, `CP210X`, `PL2303`, `CAN_RAW` | `y` | External USB Wi-Fi dongles, UARTs, SocketCAN |
| **Filesystems** | `CONFIG_EXT4_FS`, `CONFIG_F2FS_FS`, `CONFIG_SDFAT_USE_FOR_EXFAT`, `CONFIG_BTRFS_FS`, `CONFIG_NTFS_FS` | `y` | `BTRFS_FS_POSIX_ACL=y`, `LIBCRC32C=y`; **NTFS is read-only (`NTFS_RW` not set)** |
| **Memory & Exec** | `CONFIG_ZRAM`, `CONFIG_KSM`, `CONFIG_BINFMT_MISC` | `y` | ZRAM (LZO/LZ4), KSM deduplication, `binfmt_misc` for QEMU/Box64 |
| **GPU** | `CONFIG_MALI_MIDGARD`, `CONFIG_MALI_TMIX_R16P0` | `y` | Mali-G71 r16p0 driver |
| **Debug** | `CONFIG_DEBUG_INFO`, `CONFIG_KSU_DEBUG`, `CONFIG_WIREGUARD_DEBUG` | `not set` | Disabled in release build |

---

## Roadmap (Evaluated, Deferred from Linux 4.4 LTS)

The following features were evaluated for `v3.8.0` and intentionally deferred because they require invasive multi-hundred/thousand-line backports onto `4.4.302`:

- **`zstd` for ZRAM:** Linux `4.4` ships `LZO`/`LZ4` in `drivers/block/zram/`; `zstd` requires backporting `lib/zstd/`, `crypto/zstd.c`, and the `zcomp` backend from Linux 4.14+.
- **Modern `eBPF` backports:** `CONFIG_BPF=y`, `CONFIG_BPF_SYSCALL=y`, and `CONFIG_BPF_JIT=y` are enabled, while modern BTF / ringbuf / CO-RE features require large 5.x+ verifier/subsystem backports.
- **`SUSFS`:** Requires extensive VFS/`procfs`/dentry patches that conflict with clean minimal-diff maintenance.
- **CPU/GPU OC & DVFS tweaks:** Custom voltage/frequency tables and thermal/DVFS tuning deferred to avoid stability regressions on daily-driver builds.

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
mkdir -p out && cp config-4.4.302-catgroupmeow-v3.8.0 out/.config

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
| [**`kernel` / `v3.9.0-kvm`**](https://github.com/catgroupmeowofficial/kernel/releases/tag/v3.9.0-kvm) | `installer-twrp-anykernel3-v3.9.0-kvm.zip` | **EXPERIMENTAL** AnyKernel3 TWRP installer (`4.4.302-catgroupmeow-v3.9.0-kvm`, TrustZone EL2/KVM) |
| [**`kernel` / `v3.9.0-kvm`**](https://github.com/catgroupmeowofficial/kernel/releases/tag/v3.9.0-kvm) | `config-4.4.302-catgroupmeow-v3.9.0-kvm` | Active `v3.9.0-kvm` kernel `.config` |
| [**`kernel` / `v3.8.0`**](https://github.com/catgroupmeowofficial/kernel/releases/tag/v3.8.0) | `installer-twrp-anykernel3-v3.8.0.zip` | AnyKernel3 TWRP installer (`4.4.302-catgroupmeow-v3.8.0` kernel `Image`) |
| [**`kernel` / `v3.8.0`**](https://github.com/catgroupmeowofficial/kernel/releases/tag/v3.8.0) | `config-4.4.302-catgroupmeow-v3.8.0` | Active `v3.8.0` kernel `.config` |
| [**`kernel` / `v3.7.12`**](https://github.com/catgroupmeowofficial/kernel/releases/tag/v3.7.12) | `installer-twrp-anykernel3.zip` | Previous AnyKernel3 TWRP installer (`v3.7.12`) |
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
