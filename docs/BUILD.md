# Building CatGroupMeow Kernel (`4.4.302-catgroupmeow-v3.7.12`)

> **Build Verification Status:** **Untested against full sources in this repository** (`kernel/` source tree upload is currently pending).
> All configuration flags, version strings, toolchain details, and boot parameters below were verified directly against the live target device (`Samsung Galaxy S8 / dreamlte`) via `/proc/version`, `/proc/config.gz`, and block device metadata.

---

## Target Overview

| Property | Value |
| :--- | :--- |
| **Device** | Samsung Galaxy S8 (`SM-G950F`, `dreamlte` / `universal8895`) |
| **Architecture** | `arm64` (`aarch64`) |
| **Kernel Base** | Linux `4.4.302` LTS |
| **Release String (`uname -r`)** | `4.4.302-catgroupmeow-v3.7.12` |
| **Reference Build Environment** | Container `root@13b8243f5762`, `gcc version 8.4.0 (Ubuntu/Linaro 8.4.0-3ubuntu1)` |
| **Boot Partition** | `/dev/block/platform/11120000.ufs/by-name/BOOT` (`-> /dev/block/sda7`) |

---

## 1. Requirements

### Host OS & Packages (Ubuntu / Debian)

Install the standard Linux 4.4 ARM64 cross-compilation dependencies:

```bash
sudo apt-get update
sudo apt-get install -y \
  bc bison flex build-essential libncurses5-dev libssl-dev \
  libelf-dev kmod cpio python3 git curl xz-utils lz4 device-tree-compiler \
  gcc-aarch64-linux-gnu g++-aarch64-linux-gnu
```

*(Note: for `boot.img` packing, you will also need `mkbootimg` from AOSP `system/tools/mkbootimg` or an AnyKernel3 flashable template.)*

### Recommended Cross-Compiler (GCC 8.x)

Checking `/proc/version` on the running device confirms the kernel was compiled with:

```text
gcc version 8.4.0 (Ubuntu/Linaro 8.4.0-3ubuntu1)
```

Because Linux `4.4.x` is an older LTS codebase, **we strongly recommend an `aarch64-linux-gnu-gcc` 8.x toolchain** (such as Ubuntu/Linaro GCC `8.4.0` or kernel.org `gcc-8.5.0-nolibc` for `aarch64-linux`). Modern GCC `12+` / `13+` compilers introduce stricter warnings-as-errors that often break Linux `4.4` builds without extra `KCFLAGS` workarounds (see [Troubleshooting](#7-troubleshooting)).

Example if using a standalone GCC 8.x toolchain (e.g., `/opt/gcc-8.5.0-nolibc/aarch64-linux/bin`):

```bash
export PATH=/opt/gcc-8.5.0-nolibc/aarch64-linux/bin:$PATH
export CROSS_COMPILE=aarch64-linux-
```

If using Ubuntu's system cross-compiler (GCC 8/9):

```bash
export CROSS_COMPILE=aarch64-linux-gnu-
```

Verify the compiler before building:

```bash
${CROSS_COMPILE}gcc --version
```

---

## 2. Get the Source

Clone this repository:

```bash
git clone https://github.com/catgroupmeowoffical/kernel.git
cd kernel
```

> **Note on Repository State:** At the time of writing, this repository hosts documentation (`docs/`, `SECURITY.md`) and the `s8hid` KernelSU module (`module/`), while the `kernel/` kernel source directory is still pending upload. Once `kernel/` is uploaded (or if you unpack a matching release tarball), enter the kernel source directory:
>
> ```bash
> cd kernel
> ```

---

## 3. Get the Active Kernel Config

You can extract the exact configuration of the running kernel directly from `/proc/config.gz` on the Samsung Galaxy S8 (`CONFIG_IKCONFIG_PROC=y` is enabled).

> **CRITICAL WARNING — Two Concatenated Blocks in `/proc/config.gz`:**
> On `4.4.302-catgroupmeow-v3.7.12`, `/proc/config.gz` (`11,248` lines total) contains **two concatenated kernel configs**:
> - Lines `1–5540`: a stale `# Linux/arm64 4.4.111 Kernel Configuration` fragment (where `CONFIG_USB_CONFIGFS_F_HID` is **not set** and `CONFIG_LOCALVERSION` is empty).
> - Lines `5541–11248`: the **active** `# Linux/arm64 4.4.302 Kernel Configuration`.
>
> Running `zcat /proc/config.gz > .config` without stripping the first block will include stale `4.4.111` values and cause `grep` checks to return misleading results.

Always extract starting from line `5541`:

```bash
# On the phone (via SSH or adb shell), or copy over SSH to your build host:
adb shell "zcat /proc/config.gz | tail -n +5541" > phone.config

# Verify you captured ONLY the 4.4.302 block (should print exactly 1 header line):
grep -n "Linux/arm64" phone.config
# Expected: 3:# Linux/arm64 4.4.302 Kernel Configuration
```

---

## 4. Configure

Create an out-of-tree build directory (`out/`), initialize a baseline `defconfig`, apply the extracted active config, and normalize it with `olddefconfig`:

```bash
export ARCH=arm64
export CROSS_COMPILE=aarch64-linux-gnu-   # or aarch64-linux- for standalone GCC 8.5

mkdir -p out
make O=out ARCH=$ARCH CROSS_COMPILE=$CROSS_COMPILE exynos8895-dreamlte_defconfig

# Overwrite with the verified 4.4.302 config extracted in Step 3
cp phone.config out/.config

# Resolve any Kconfig dependencies cleanly
yes "" | make O=out ARCH=$ARCH CROSS_COMPILE=$CROSS_COMPILE olddefconfig
```

### Guaranteed `CONFIG_*` Options (Verified on Device)

All of the following options were verified as **enabled** in the active `4.4.302` block (`zcat /proc/config.gz | tail -n +5541`):

| Option | Active Value | Purpose |
| :--- | :--- | :--- |
| `CONFIG_LOCALVERSION` | `"-catgroupmeow-v3.7.12"` | Sets the custom `uname -r` suffix |
| `CONFIG_LOCALVERSION_AUTO` | *not set* | Prevents `-g<sha>` git hash suffix |
| `CONFIG_USB_GADGET` | `y` | USB Gadget core framework |
| `CONFIG_USB_CONFIGFS` | `y` | ConfigFS composite USB gadget interface |
| `CONFIG_USB_F_HID` | `y` | USB HID gadget function driver |
| `CONFIG_USB_CONFIGFS_F_HID` | `y` | Exposes `/dev/hidg*` via ConfigFS (required by `module/` `s8hid`) |
| `CONFIG_ANDROID` | `y` | Android kernel subsystem |
| `CONFIG_ANDROID_BINDER_IPC` | `y` | Android Binder IPC driver |
| `CONFIG_ANDROID_BINDER_DEVICES` | `"binder,hwbinder,vndbinder"` | Binder device nodes |
| `CONFIG_ASHMEM` | `y` | Android Anonymous Shared Memory |
| `CONFIG_KSU` | `y` | KernelSU support |
| `CONFIG_KSU_MANUAL_HOOK` | `y` | Manual hook integration (no `kprobes` required) |
| `CONFIG_MODULES` | `y` | Loadable kernel modules (`.ko`) |
| `CONFIG_IKCONFIG` / `CONFIG_IKCONFIG_PROC` | `y` / `y` | Embeds config and exposes `/proc/config.gz` |
| `CONFIG_BUILD_ARM64_APPENDED_DTB_IMAGE` | *not set* | Produces standalone uncompressed `Image` (DTB kept separate) |

### How to Verify / Force-Enable Required Flags

If you are starting from a stock `defconfig` instead of `phone.config`, ensure the critical HID, Android, and KernelSU options are enabled via `scripts/config` before running `olddefconfig`:

```bash
./scripts/config --file out/.config \
  --set-str LOCALVERSION "-catgroupmeow-v3.7.12" \
  -d LOCALVERSION_AUTO \
  -e USB_GADGET \
  -e USB_CONFIGFS \
  -e USB_F_HID \
  -e USB_CONFIGFS_F_HID \
  -e ANDROID \
  -e ANDROID_BINDER_IPC \
  -e ASHMEM \
  -e MODULES

make O=out ARCH=$ARCH CROSS_COMPILE=$CROSS_COMPILE olddefconfig
```

Verify the final `out/.config`:

```bash
grep -E '^(CONFIG_LOCALVERSION|CONFIG_USB_CONFIGFS_F_HID|CONFIG_USB_F_HID|CONFIG_ANDROID|CONFIG_ANDROID_BINDER_IPC|CONFIG_ANDROID_BINDER_DEVICES|CONFIG_ASHMEM|CONFIG_KSU|CONFIG_KSU_MANUAL_HOOK)=' out/.config
```

---

## 5. Build

Run the build using all available CPU threads (or cap to `-j2` / `-j4` on hosts with 4 GB RAM or less to avoid OOM):

```bash
make -j$(nproc) O=out ARCH=arm64 CROSS_COMPILE=$CROSS_COMPILE Image dtbs modules
```

> **Note:** If the source tree separates or omits `arch/arm64/boot/dts/` (as done when keeping the stock/LineageOS DTB), build `Image` and `modules` without `dtbs`:
>
> ```bash
> make -j$(nproc) O=out ARCH=arm64 CROSS_COMPILE=$CROSS_COMPILE Image modules
> ```

Optional: collect built kernel modules into a staging directory:

```bash
make O=out ARCH=arm64 CROSS_COMPILE=$CROSS_COMPILE INSTALL_MOD_PATH=../modules-out modules_install
```

---

## 6. Output Artifacts

After a successful build, the main artifacts are located under `out/`:

| Artifact | Path | Description |
| :--- | :--- | :--- |
| **Kernel Image** | `out/arch/arm64/boot/Image` | Uncompressed ARM64 kernel binary (`CONFIG_BUILD_ARM64_APPENDED_DTB_IMAGE` is not set) |
| **Device Tree Blobs** | `out/arch/arm64/boot/dts/exynos/*.dtb` | Compiled Exynos 8895 DTBs (when `dtbs` is built) |
| **Kernel Modules** | `out/**/*.ko` (or `../modules-out/`) | Loadable kernel modules |
| **Symbols & Debug ELF** | `out/vmlinux`, `out/System.map`, `out/Module.symvers` | Unstripped ELF and symbol map for debugging / out-of-tree module builds |

---

## 7. Pack `boot.img`

You can package the compiled `Image` either with `mkbootimg` or with an AnyKernel3 zip.

### Option A: `mkbootimg`

First, pull your current device `boot.img` (or extract `ramdisk.cpio.gz` and `dtb.img` from your existing ROM/TWRP backup) because **ramdisk, DTB, cmdline, and offsets depend on your ROM and recovery**:

```bash
# Example on-device dump (requires root)
dd if=/dev/block/platform/11120000.ufs/by-name/BOOT of=/sdcard/stock-boot.img bs=4M
```

Repack with `mkbootimg` using Galaxy S8 (`exynos8895` / `dreamlte`) standard base and offsets:

```bash
mkbootimg \
  --kernel out/arch/arm64/boot/Image \
  --ramdisk ramdisk.cpio.gz \
  --dt dtb.img \
  --cmdline "console=ram oops=panic ..." \
  --base 0x10000000 \
  --kernel_offset 0x00008000 \
  --ramdisk_offset 0x01000000 \
  --tags_offset 0x00000100 \
  --pagesize 2048 \
  --os_version 14.0.0 \
  --os_patch_level 2024-08 \
  -o boot-catgroupmeow.img
```

> **Note:** Exact `--ramdisk_offset`, `--tags_offset`, `--cmdline`, `--os_version`, and whether `--dt` (Samsung `dtbhtoolExynos` dt.img) vs `--second` is used **must match the values printed when unpacking your ROM's stock `boot.img`** (`unpackbootimg` / `magiskboot unpack`).

### Option B: AnyKernel3 (Recommended for TWRP Flashing)

To avoid altering your existing ramdisk or DTB, place `out/arch/arm64/boot/Image` inside an **AnyKernel3** zip configured for `dreamlte` (`BLOCK=auto`, `IS_SLOT_DEVICE=0`, `split_boot; flash_boot;`) and flash it from TWRP. Always take a TWRP backup of the `Boot` partition beforehand.

---

## 8. Verify (After Flashing)

Boot the device and run the following checks via SSH, Termux, or `adb shell`:

```bash
# 1. Verify kernel release string
uname -r
# Expected: 4.4.302-catgroupmeow-v3.7.12

# 2. Verify full uname and build metadata
uname -a
cat /proc/version

# 3. Verify HID gadget, Android Binder, Ashmem, and KernelSU in active config
zcat /proc/config.gz | tail -n +5541 | grep -E '^(CONFIG_USB_CONFIGFS_F_HID|CONFIG_USB_F_HID|CONFIG_ANDROID|CONFIG_ANDROID_BINDER_IPC|CONFIG_ASHMEM|CONFIG_KSU)='

# 4. Verify USB HID gadget subsystem is available for the module/ scripts
ls -la /sys/class/hidg /config/usb_gadget 2>/dev/null || true
```

---

## 9. Troubleshooting

### 1. Build Errors with Modern GCC (`gcc-12` / `gcc-13`+) on Linux `4.4`

- **Symptom:** Compilation aborts on warnings promoted to errors (`-Werror`), such as `-Wstringop-truncation`, `-Wpacked-not-aligned`, `-Warray-bounds`, `-Wattribute-alias`, or `unrecognized command line option '-Wno-gcc-compat'`.
- **Cause:** Linux `4.4.302` was written for older GCC toolchains (reference build used **GCC 8.4.0**). Newer host cross-compilers (Ubuntu 22.04/24.04 default `aarch64-linux-gnu-gcc` 11/12/13) are much stricter.
- **Fix:**
  1. Install and use **GCC 8.x or 9.x** (`aarch64-linux-gnu-gcc-8` or standalone `gcc-8.5.0-nolibc`).
  2. If forced to test with a newer GCC, suppress fatal warning flags via `KCFLAGS`:
     ```bash
     make -j$(nproc) O=out ARCH=arm64 CROSS_COMPILE=$CROSS_COMPILE \
       KCFLAGS="-Wno-error -Wno-stringop-truncation -Wno-packed-not-aligned" Image
     ```

### 2. `/proc/config.gz` Shows `CONFIG_USB_CONFIGFS_F_HID is not set`

- **Symptom:** `zcat /proc/config.gz | grep CONFIG_USB_CONFIGFS_F_HID` prints `# CONFIG_USB_CONFIGFS_F_HID is not set` first.
- **Cause:** `/proc/config.gz` contains a stale `4.4.111` block on lines `1–5540` before the active `4.4.302` block on lines `5541–11248`.
- **Fix:** Always slice from line `5541`:
  ```bash
  zcat /proc/config.gz | tail -n +5541 | grep CONFIG_USB_CONFIGFS_F_HID
  # Output: CONFIG_USB_CONFIGFS_F_HID=y
  ```

### 3. `find: 'arch/arm64/boot/dts/': No such file or directory` or Missing `dtbs`

- **Symptom:** Running `make dtbs` fails or warns when the tree omits DTS files.
- **Fix:** Build `Image` (and `modules`) only, and flash via AnyKernel3 (`split_boot; flash_boot;`) or reuse the stock `dtb.img` from your device's existing `boot.img`.

### 4. KernelSU Compilation / Hook Errors on Linux `4.4`

- **Symptom:** Errors such as `unknown type name 'syscall_fn_t'`, `implicit declaration of function 'MODULE_IMPORT_NS'`, or missing `uapi/supercall.h`.
- **Cause:** Linux `4.4` does not support newer GKI/kprobe/syscall-table KernelSU hooks (`CONFIG_KPROBES` is not used here).
- **Fix:** Ensure you use a Linux `4.4`-compatible KernelSU branch with **manual hooks** (`CONFIG_KSU_MANUAL_HOOK=y`), where hooks are placed in `kernel/reboot.c`, `fs/exec.c`, `fs/open.c`, and `fs/stat.c`.

### 5. Out-of-Memory (`cc1` Killed) During `make -j$(nproc)`

- **Symptom:** Compiler processes exit with `Killed` or `signal 9` on 2–4 GB RAM VMs/containers.
- **Fix:** Reduce parallelism to `-j2` or `-j4`:
  ```bash
  make -j2 O=out ARCH=arm64 CROSS_COMPILE=$CROSS_COMPILE Image modules
  ```

### 6. AnyKernel3 `ERROR 1` in TWRP

- **Symptom:** TWRP aborts when `getprop ro.product.device` returns an empty string in recovery.
- **Fix:** Set `do.devicecheck=0` inside `properties() { ... }` in `anykernel.sh` or handle empty `getprop` values gracefully as a non-fatal warning.
