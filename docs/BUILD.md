# Building CatGroupMeow Kernel (`4.4.302-catgroupmeow-v3.7.12`)

This guide covers building the **CatGroupMeow Kernel** for the **Samsung Galaxy S8 (`SM-G950F` / `dreamlte`, Exynos 8895, `arm64`)** using the exact kernel configuration extracted from the running device and the release source tarball.

> **Version note:** `4.4.302` is the upstream Linux LTS kernel base; `-catgroupmeow-v3.7.12` is our custom `CONFIG_LOCALVERSION` build tag. See [`docs/VERSIONING.md`](VERSIONING.md) for details.

---

## 1. Prerequisites

On Ubuntu/Debian (matching our build environment — `gcc version 8.4.0 (Ubuntu/Linaro 8.4.0-3ubuntu1)` in Docker container `root@13b8243f5762`):

```bash
sudo apt update
sudo apt install -y \
  build-essential \
  bc \
  bison \
  flex \
  libssl-dev \
  libelf-dev \
  libncurses-dev \
  xz-utils \
  python3 \
  git \
  curl \
  zip \
  gcc-aarch64-linux-gnu
```

If you prefer using a standalone `aarch64` GCC 8.x toolchain (e.g., Linaro GCC 8.4/8.5 or `gcc-8.5.0-nolibc`) to match the original `#15 SMP PREEMPT` build closely, put its `bin/` directory on `PATH` and adjust `CROSS_COMPILE` accordingly. Modern GCC 12+/13+ compilers introduce stricter warnings-as-errors that can break older Linux 4.4 builds without extra `KCFLAGS` overrides.

| Property | Value |
| :--- | :--- |
| **Device** | Samsung Galaxy S8 (`SM-G950F`, `dreamlte` / `universal8895`) |
| **Architecture** | `arm64` (`aarch64`) |
| **Boot Partition** | `/dev/block/platform/11120000.ufs/by-name/BOOT` (`-> /dev/block/sda7`) |

---

## 2. Download Kernel Sources & Config

Download the source tarball from the [**`v3.7.12` GitHub Release**](https://github.com/catgroupmeowoffical/kernel/releases/tag/v3.7.12) and clone this repository for the exact config, patches, and docs:

```bash
git clone https://github.com/catgroupmeowoffical/kernel.git cgm-kernel-meta
cd cgm-kernel-meta

# Download and extract the full source tree tarball from Releases (replace with gh or browser if private)
gh release download v3.7.12 -R catgroupmeowoffical/kernel \
  -p 'linux-4.4.302-catgroupmeow-v3.7.12-src.tar.xz'

tar -xJf linux-4.4.302-catgroupmeow-v3.7.12-src.tar.xz
cd linux-4.4.302-catgroupmeow-v3.7.12
```

> **Note on source snapshot:** The source tree includes our BakaSU integration (`drivers/kernelsu/`), WireGuard (`net/wireguard/`), Android firmware search paths (`drivers/base/firmware_class.c`), Mali-G71 driver (`drivers/gpu/arm/b_r16p0`), and all CGM patches (also saved separately under `kernel/patches/`).

---

## 3. Apply the Exact Kernel Config

The active running kernel configuration extracted from `/proc/config.gz` (lines `5541–11248`, verified byte-for-byte identical to the build server's `out/.config`) is provided at `kernel/config-4.4.302-catgroupmeow-v3.7.12`.

> **Important `/proc/config.gz` note:** On the running device, `/proc/config.gz` contains **two concatenated configs** (`11,248` lines total): lines `1–5540` are a stale `4.4.111` header fragment, while lines `5541–11248` are the real active `4.4.302-catgroupmeow-v3.7.12` config. Always use the active block provided in this repository!

```bash
mkdir -p out
cp ../kernel/config-4.4.302-catgroupmeow-v3.7.12 out/.config
```

Alternatively, to start from the base Exynos 8895 defconfig included in the source tree:

```bash
export ARCH=arm64
export CROSS_COMPILE=aarch64-linux-gnu-
make O=out ARCH=arm64 exynos8895-dreamlte_defconfig
```

Refresh the configuration against the tree without changing enabled symbols:

```bash
export ARCH=arm64
export CROSS_COMPILE=aarch64-linux-gnu-
yes "" | make O=out ARCH=arm64 olddefconfig
```

---

## 4. Build the Kernel

```bash
export ARCH=arm64
export CROSS_COMPILE=aarch64-linux-gnu-
export KBUILD_BUILD_USER=root
export KBUILD_BUILD_HOST=build

# Optional: override LOCALVERSION (already set in out/.config)
# ./scripts/config --file out/.config --set-str LOCALVERSION "-catgroupmeow-v3.7.12"

make O=out ARCH=arm64 -j$(nproc)
```

Verify key features in `out/.config` before or after building:

```bash
grep -E '^(CONFIG_LOCALVERSION|CONFIG_KSU|CONFIG_USB_F_HID|CONFIG_USB_CONFIGFS_F_HID|CONFIG_ANDROID_BINDER_IPC|CONFIG_ASHMEM|CONFIG_WIREGUARD|CONFIG_MALI_MIDGARD)=' out/.config
```

The compiled kernel image is written to:

```text
out/arch/arm64/boot/Image
```

Expected size is ~33–34 MB uncompressed (`34,235,640` bytes for the `#15 SMP PREEMPT` release build).

---

## 5. Package & Flash (AnyKernel3)

> **Warning:** Always back up your current `boot` partition in TWRP before flashing a custom kernel.

1. Place `out/arch/arm64/boot/Image` into your AnyKernel3 `dreamlte` template directory alongside `anykernel.sh`, `META-INF/`, and `tools/`.
2. Create the flashable zip:
   ```bash
   zip -r9 Kernel-catgroupmeow-v3.7.12-dreamlte.zip anykernel.sh Image META-INF tools
   ```
3. Boot into **TWRP**, take a backup of **Boot**, and flash the `.zip`.
4. Reboot and verify:
   ```bash
   adb shell uname -a
   # Expected: Linux ... 4.4.302-catgroupmeow-v3.7.12 #... SMP PREEMPT ... aarch64
   ```

---

## 6. Installing the Included HID KernelSU Module (`s8hid v4.4`)

After booting the kernel, install our companion USB HID Keyboard+Mouse module from [`hid-module-v1.0`](https://github.com/catgroupmeowoffical/kernel/releases/tag/hid-module-v1.0) (source in [`module/`](../module/)):

```bash
su -c "ksud module install /sdcard/Download/hid-module-v1.0.zip"
```

Or install it through the KernelSU Manager app and reboot.

---

## 7. CGM Patch Series Reference

Individual unified diffs extracted against the `v3.4` base tree are kept in `kernel/patches/` for review:

| Patch | File(s) | Purpose |
| --- | --- | --- |
| `01-f_hid-cgm-v38-v50.patch` | `drivers/usb/gadget/function/f_hid.c` | Churn-safe unbind/rebind (UAF/double-free fix), `req->status` leak fix, NUL padding trim, host protocol (`SET_PROTOCOL`/`GET_PROTOCOL`) handling |
| `02-configfs-cgm-v43-v44.patch` | `drivers/usb/gadget/configfs.c` | Bind HID functions first & keep HID alive across Android USB-set changes *(snapshot modified at 18:06 UTC, right after `#16`)* |
| `03-jump-label-init-cgm-v42.patch` | `init/main.c` | Restore missing `jump_label_init()` call to prevent `STATIC_KEY_CHECK_USE()` warnings |
| `04-ramoops-panic-fixes-cgm-v45-v46.patch` | `drivers/staging/samsung/sec_debug.c`, `arch/arm64/kernel/smp.c` | Prevent `sec_debug_dump_cpu_stat()` and idle CPU stop dumps from evicting real Oops/Call trace from the 27 KB ramoops window |
| `05-fimc-is2-querycap-cgm-v47.patch` | `drivers/media/platform/exynos/fimc-is2/fimc-is-video-{vra,isp,dis,scc,scp}.c` | Fix `video_drvdata()` pointer type mismatch oops during `VIDIOC_QUERYCAP` (e.g., Firefox camera enumeration) |
| `06-bakasu-manual-hooks.patch` | `fs/exec.c`, `fs/stat.c` | BakaSU manual syscall hooks (`ksu_handle_execveat`, `ksu_handle_stat`, etc.) |
