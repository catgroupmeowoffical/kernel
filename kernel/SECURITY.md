# Security Policy

## Supported versions

| Version | Supported |
|---|---|
| v3.4 (Linux 4.4.302, `main` branch) | ✅ |

Only the latest release of the `main` branch receives security fixes.

## Reporting a vulnerability

If you discover a security vulnerability in this kernel tree (including in the
CGM patches: KernelSU integration in `drivers/kernelsu`, firmware path changes
in `drivers/base/firmware_class.c`, or the Mali hardening in
`drivers/gpu/arm/b_r16p0`), please open a GitHub issue in this repository with
a minimal description and, if possible, a reproducer or patch suggestion.

Please **do not** include working exploit code in public issues.

For upstream Linux kernel vulnerabilities affecting 4.4, also consider
reporting/verifying against upstream stable trees — this project tracks
Linux 4.4.302.

## Scope

- Kernel source in this repository (all subdirectories).
- Defconfigs: `arch/arm64/configs/cgm8895-v34_defconfig`.
- CGM patches: KernelSU manual hooks, Android firmware paths, Mali
  CVE-2022-38181 hardening, panic fixes.

## What is out of scope

- Userland (NetHunter app, KernelSU manager app, Magisk, recoveries).
- Device firmware and TrustZone components not part of this tree.
- Flashable zip packaging created by third parties (no ready flashable zips
  are distributed from this repository — only the raw `Image` file).
