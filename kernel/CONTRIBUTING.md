# Contributing to cgm-8895-nethunter-ksu

Thanks for your interest in improving this kernel tree!

## Basics

- Base: Linux 4.4.302, Samsung universal8895 device sources.
- Target devices: Samsung Galaxy S8 (`dreamlte`), S8+ (`dream2lte`), Note 8 (`greatlte`) — Exynos 8895.
- License: GPL-2.0 (see [COPYING](COPYING)). All contributions must be GPL-2.0 compatible.

## How to contribute

1. Fork the repository and create your branch from `main`.
2. Make your changes, keeping the upstream Linux/Samsung coding style
   (see `Documentation/CodingGuidelines` in older trees; in 4.4 see
   `Documentation/` and `scripts/checkpatch.pl`).
3. Build-test before submitting:

   ```bash
   make O=out ARCH=arm64 cgm8895-v34_defconfig
   make O=out ARCH=arm64 -j$(nproc)
   ```

4. Run `scripts/checkpatch.pl` on your patches and fix warnings where
   reasonable.
5. Open a pull request with a clear description: what the change does, which
   devices it affects, and how you tested it.

## Areas of interest

- Stability fixes (panic paths, drivers used on dream/dream2/great devices).
- Security backports from newer kernels (e.g. Mali GPU driver in
  `drivers/gpu/arm/b_r16p0`).
- NetHunter features: HID gadget support, monitor mode for supported Wi-Fi
  chips.
- KernelSU integration in `drivers/kernelsu` (manual hooks).

## Rules

- Do not commit build artifacts (`out/`, `Image`, zip files). `.gitignore`
  covers them.
- Do not include proprietary blobs, personal data, or unrelated code.
- Keep commits small and focused; describe the "why", not just the "what".
