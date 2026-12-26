# cgm-8895-nethunter-ksu

**Full Linux kernel source tree — Linux 4.4.302 with CGM fixes for Samsung Galaxy S8 / S8+ / Note 8 (Exynos 8895).**

This repository contains the **complete, buildable kernel source** for `cgm-8895-nethunter-ksu` — a custom kernel based on the Samsung universal8895 sources (Linux 4.4), with a set of stability, security and functional patches applied.

## Supported devices

| Device | Model | Codename |
|---|---|---|
| Samsung Galaxy S8 | SM-G950F | `dreamlte` |
| Samsung Galaxy S8+ | SM-G955F | `dream2lte` |
| Samsung Galaxy Note 8 | SM-N950F | `greatlte` |

## Features

- **KernelSU (manual hooks)** — manual syscall hook integration under `drivers/kernelsu`; enable via `CONFIG_KSU_MANUAL_HOOK`.
- **Android firmware paths** — `drivers/base/firmware_class.c` extended with the standard Android firmware search paths (`/vendor/firmware`, `/vendor/etc/firmware`, `/odm/firmware`, `/system/etc/firmware`, `/firmware/image`), so Wi-Fi/BT/modem firmware loads correctly on stock Android partitions.
- **Mali hardening (CVE-2022-38181)** — backported hardening for the Mali GPU kernel driver in `drivers/gpu/arm/b_r16p0`.
- **Panic fixes** — several fixes to reduce kernel panics / improve stability under load.
- **NetHunter support** — HID gadget / monitor-mode support suitable for the NetHunter mobile pentest platform.

The base is Linux **4.4.302** (upstream stable), Samsung `universal8895` device code under `arch/arm64/configs/` and `drivers/`, Mali `b_r16p0` driver under `drivers/gpu/arm/`.

## Building

Standard kernel build. You need an `aarch64` cross toolchain (e.g. `aarch64-linux-gnu-gcc` or an Android arm64 GCC/Clang toolchain) on your `PATH`.

```bash
git clone https://github.com/catgroupmeowoffical/cgm-8895-nethunter-ksu.git
cd cgm-8895-nethunter-ksu

export CROSS_COMPILE=aarch64-linux-gnu-
export ARCH=arm64

make O=out ARCH=arm64 cgm8895-v34_defconfig
make O=out ARCH=arm64 -j$(nproc)
```

The kernel image is produced at:

```
out/arch/arm64/boot/Image
```

No special build scripts are required — plain `make` is all you need. If you previously built in `out/`, run `make O=out mrproper` before reconfiguring.

## Installing

> **Important:** ready flashable zips are **NOT distributed** with this project.
> The **raw kernel image** (`Image`) is available as a release asset for advanced users.
> To install it you must build/pack your own `AnyKernel3` zip (or flash the raw image yourself with Heimdall/fastboot-equivalent tools) — you need a matching ramdisk and DTB from your own device/ROM.
> If you are not comfortable with that, build the kernel from this source tree and pack it with a standard [AnyKernel3](https://github.com/osm0sis/AnyKernel3) template yourself.

Generic flash flow for advanced users:

1. Build `out/arch/arm64/boot/Image` as described above.
2. Put it into an AnyKernel3 zip template configured for `dreamlte` / `dream2lte` / `greatlte`.
3. Flash the zip from a custom recovery.

## License

The kernel source is licensed under **GPL-2.0** (see [COPYING](COPYING)), like the mainline Linux kernel.
