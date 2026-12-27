# Flashing the Kernel (TWRP + AnyKernel3)

How to install **CatGroupMeow Kernel `4.4.302-catgroupmeow-v3.7.12`** on a Samsung Galaxy S8 (`SM-G950F` / `dreamlte`, Exynos 8895) using TWRP and the AnyKernel3 installer.

## What the installer contains

`installer-twrp-anykernel3.zip` (from the [v3.7.12 release](https://github.com/catgroupmeowofficial/kernel/releases/tag/v3.7.12)):

| File | Purpose |
| --- | --- |
| `Image` | The kernel binary — `Linux version 4.4.302-catgroupmeow-v3.7.12 #15 SMP PREEMPT Thu Dec 24 17:05:04 UTC 2026` (same build that runs on the reference device) |
| `anykernel.sh` | AnyKernel3 config: `BLOCK=boot` (auto-detected via `/dev/block/platform/*/by-name/boot`), `do.modules=0` (no modules installed), `do.devicecheck=0` |
| `META-INF/`, `tools/` | AnyKernel3 updater + `busybox` + the `magiskboot` boot-image utility (its **only** role here is unpack/repack of `boot.img` — nothing in the zip installs Magisk root; licenses kept in `LICENSE` / `README-AK3.md` inside the zip) |

> **Note:** the zip contains the kernel `Image` only — it does **not** flash a device tree blob. The DTB already present in your `boot` partition is left untouched, which is correct here: the CGM patches (USB ConfigFS HID persistence, BakaSU manual hooks, jump-label init, ramoops fixes, fimc-is2 querycap) do not modify the DTB.

## Requirements

- Samsung Galaxy S8 (`SM-G950F` / `dreamlte`, Exynos 8895) — other S8 variants (`dream2lte` / S8+, Qualcomm S8) are **not** the build target
- **Unlocked bootloader** (OEM unlock) and TWRP already flashed as the recovery
- The installer zip downloaded to internal storage / microSD / USB-OTG
- Battery ≥ 50 %

## 1. Back up (mandatory)

1. Boot TWRP: power off → hold **Power + Bixby + Volume Up** until TWRP loads.
2. **Backup →** tick at least **`Boot`** (recommended: `EFS`, `System`, `Data` as space allows) → **Swipe to Backup**.
3. Keep the backup on microSD/USB-OTG if possible — it is your one-step rollback path.

## 2. Install

1. **Install** → select `installer-twrp-anykernel3.zip` → **Swipe to confirm Flash**.
2. Wait for `…done` / AnyKernel3 completion banner.
3. Recommended: **Wipe → Advanced Wipe →** `Cache` and `Dalvik`.
4. **Reboot → System**.

First boot after a kernel flash can take noticeably longer than usual.

Verify afterwards:

```bash
uname -a
# Linux ... 4.4.302-catgroupmeow-v3.7.12 #15 SMP PREEMPT Thu Dec 24 17:05:04 UTC 2026 aarch64 GNU/Linux
```

## 3. Roll back

- Boot TWRP → **Restore** → pick the backup from step 1 → restore **`Boot`** → reboot; **or**
- Reflash the stock `boot` image in Download Mode (**Power + Bixby + Volume Down**, then **Volume Up** to confirm) with Samsung's Odin tool (not hosted here).

## Supported Android versions

| Android Version | Status | Notes |
| --- | --- | --- |
| **7 / 8 / 9** | Yes | Native Exynos 8895 / Samsung One UI (Pie, `p`) era kernel base |
| **10 – 13** (GSI / custom) | Ports | Community GSI / LineageOS ports; `binder`, `hwbinder`, `vndbinder` enabled |
| **14** (custom) | **Active target** | Reference device runs Android 14 (SDK 34) on `4.4.302-catgroupmeow-v3.7.12` |

## Troubleshooting

| Symptom | Explanation |
| --- | --- |
| TWRP shows a **device warning** before flashing | Expected: `do.devicecheck=0` warns softly instead of aborting (some GSI builds return an empty `ro.product.device`). Check the device name in the message and confirm manually. |
| **ERROR 1** during flash | Usually wrong variant (Qualcomm/`dream2lte`) or corrupted download — verify the zip SHA/size and your device codename. |
| Bootloop after flash | Boot TWRP → **Restore** the `Boot` backup (step 1). |
| KernelSU manager not detecting root | This tree integrates BakaSU/KernelSU **manual hooks** (`CONFIG_KSU_MANUAL_HOOK=y`); use a compatible manager (KernelSU official / KOWSU / BakaSU). |

## No warranty

GPLv2 §15/§16: this software is provided "as is", without warranty of any kind. Flashing a custom kernel can break your installation — always keep the `Boot` backup before flashing.
