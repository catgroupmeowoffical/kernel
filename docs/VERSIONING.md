# Version Naming Explained

This document explains how the kernel version string is structured for the **CatGroupMeow Kernel** (Samsung Galaxy S8 / `exynos8895`, ARM64) and clarifies the difference between the **upstream Linux base** and our **custom build tag**.

---

## Quick Breakdown of `uname -r`

On the target device, `uname -r` outputs:

```text
4.4.302-catgroupmeow-v3.7.12
```

How to read each component:

| Component | Value | Meaning |
| :--- | :--- | :--- |
| **Upstream Base (Version + Patchlevel)** | `4.4` | **Linux 4.4 LTS** (Long-Term Support kernel series used by Exynos 8895 / Galaxy S8) |
| **Upstream Sublevel** | `302` | Upstream stable patchlevel (`4.4.302` — the final 4.4 LTS sublevel release) |
| **Our Suffix (`LOCALVERSION`)** | `-catgroupmeow-v3.7.12` | **Our custom build tag** (`catgroupmeow` project name + internal release `v3.7.12`) |
| **Full `uname -r` String** | `4.4.302-catgroupmeow-v3.7.12` | Upstream `VERSION.PATCHLEVEL.SUBLEVEL` + `CONFIG_LOCALVERSION` |

In short: **`4.4.302`** is the Linux kernel version; **`catgroupmeow-v3.7.12`** is our custom build identifier appended to it.

---

## Why `3.7.12` Is Our Build Tag, Not a Linux Kernel Version

Although this kernel is often referred to as **"3.7.12"** for short, **`3.7.12` is NOT an upstream Linux kernel version**:

1. **Upstream `kernel.org` fact:** The upstream Linux `3.7.x` branch ended at **`3.7.10`** in February 2013. A Linux `3.7.12` release never existed on `kernel.org` (`linux-3.7.11` and `linux-3.7.12` do not exist).
2. **Hardware reality:** Samsung Galaxy S8 (`exynos8895`, ARM64) launched with and relies on the **Linux 4.4 LTS** kernel series (`4.4.302` in this build), not the legacy `3.7` branch from 2012–2013 (which predates ARM64 Android/Exynos 8895 support).
3. **Project numbering:** `v3.7.12` is solely our **internal CatGroupMeow build/release number** added after the `-catgroupmeow-` prefix.

---

## `LOCALVERSION` in the Kernel Configuration

In the Linux build system (`Kbuild`), the suffix appended to `VERSION.PATCHLEVEL.SUBLEVEL` comes from `CONFIG_LOCALVERSION` (and optionally `CONFIG_LOCALVERSION_AUTO` or `EXTRAVERSION` in the top-level `Makefile`).

Checking `/proc/config.gz` on the device shows the active configuration at the end of the kernel config:

```ini
CONFIG_LOCALVERSION="-catgroupmeow-v3.7.12"
# CONFIG_LOCALVERSION_AUTO is not set
```

Notes from the device inspection:
- **Active setting:** `CONFIG_LOCALVERSION="-catgroupmeow-v3.7.12"` directly sets the `-catgroupmeow-v3.7.12` suffix reported by `uname -r` and `/proc/version`.
- **Auto git-hash suffix disabled:** `# CONFIG_LOCALVERSION_AUTO is not set` prevents `Kbuild` from appending an extra `-g<commit>` hash.
- **Merged config fragment note:** `/proc/config.gz` also contains an earlier `General setup` block (lines 44–45) with `CONFIG_LOCALVERSION=""` and `CONFIG_LOCALVERSION_AUTO=y`, which is overridden later in the config (lines 5584–5585) by `CONFIG_LOCALVERSION="-catgroupmeow-v3.7.12"` and `# CONFIG_LOCALVERSION_AUTO is not set`.
- **Build environment:** On-device `/proc/version` identifies the build as `#15 SMP PREEMPT Thu Dec 24 17:05:04 UTC 2026` built in container `root@13b8243f5762` with `gcc version 8.4.0 (Ubuntu/Linaro 8.4.0-3ubuntu1)`. The kernel source tree (`Makefile`) is not stored on the device itself.

---

## How to Check on Device

Run these read-only commands directly on the phone (via SSH, Termux, or `adb shell`) to verify the running kernel version and `LOCALVERSION` config:

```bash
# Short kernel release string (VERSION.PATCHLEVEL.SUBLEVEL + LOCALVERSION)
uname -r

# Full system, build number, date, and architecture
uname -a

# Build host, compiler, and full kernel version string
cat /proc/version

# Active LOCALVERSION settings inside the running kernel
zcat /proc/config.gz | grep -E 'LOCALVERSION|DEFAULT_HOST'
```

Expected output on the current build:

```text
$ uname -r
4.4.302-catgroupmeow-v3.7.12

$ uname -a
Linux kali 4.4.302-catgroupmeow-v3.7.12 #15 SMP PREEMPT Thu Dec 24 17:05:04 UTC 2026 aarch64 GNU/Linux

$ cat /proc/version
Linux version 4.4.302-catgroupmeow-v3.7.12 (root@13b8243f5762) (gcc version 8.4.0 (Ubuntu/Linaro 8.4.0-3ubuntu1) ) #15 SMP PREEMPT Thu Dec 24 17:05:04 UTC 2026
```

If you also inspect the kernel source tree locally on a build machine, check the upstream base fields in the top-level `Makefile`:

```bash
grep -E '^(VERSION|PATCHLEVEL|SUBLEVEL|EXTRAVERSION|NAME)' Makefile
```

---

## Version History

| Tag | Date | Notes |
| :--- | :--- | :--- |
| `v3.9.0-kvm` | `2026-12-29` | **EXPERIMENTAL** TrustZone SMC `0xC2000400` EL2 preinit for `/dev/kvm` (`kvm-v3.9.0`) |
| `v3.8.0` | `2026-12-29` | `Btrfs`, `NTFS` (RO), `USB_UAS`, `joydev`, `KSM`, `binfmt_misc`, KVM EL1 diagnostics |
| `v3.7.13` | `2026-12-26` | `KVM` config + SError soft-landing (`4.4.302-catgroupmeow-v3.7.13`) |
| `v3.7.12` | `2026-12-24` | Reference release (`4.4.302-catgroupmeow-v3.7.12`, `#15 SMP PREEMPT`) |
