# Kernel Security Configuration Audit (`4.4.302-catgroupmeow-v3.7.12`)

This document records a read-only security configuration audit performed directly against a live Samsung Galaxy S8 (`dreamlte`, `aarch64`) running the current release:

- **Kernel (`uname -a`):** `Linux kali 4.4.302-catgroupmeow-v3.7.12 #15 SMP PREEMPT Thu Dec 24 17:05:04 UTC 2026 aarch64 GNU/Linux`
- **Compiler (`/proc/version`):** `gcc version 8.4.0 (Ubuntu/Linaro 8.4.0-3ubuntu1)`
- **Audit Sources:** `/proc/config.gz` and `/proc/sys/kernel/*` (`sysctl`)

> **Build Artifact Finding (`/proc/config.gz`):**
> `/proc/config.gz` on the running kernel (`11,248` lines total) contains **two concatenated configurations**:
> 1. Lines `1–5540`: `# Linux/arm64 4.4.111 Kernel Configuration` (stale base fragment)
> 2. Lines `5541–11248`: `# Linux/arm64 4.4.302 Kernel Configuration` (active kernel config)
>
> Running `zcat /proc/config.gz | grep ... | head` without filtering returns the stale `4.4.111` header values. Runtime kernel probes (`lsmod` confirming `CONFIG_MODULES=y`, `sysctl kernel.unprivileged_bpf_disabled` confirming `CONFIG_BPF_SYSCALL=y`, and `kernel.panic_on_oops=1`) verify that **lines `5541–11248` (`4.4.302`) represent the actual running kernel configuration**. All values below are taken strictly from the active `4.4.302` block and live `sysctl` state.

---

## 1. Audited Kernel `CONFIG_*` Options (Current Build)

### Memory & Compiler Hardening

| Option | Status | Meaning & Security Impact |
| --- | --- | --- |
| `CONFIG_CC_STACKPROTECTOR` | **Enabled** (`y`) | Enables compiler stack-smashing protection infrastructure. |
| `CONFIG_CC_STACKPROTECTOR_STRONG` | **Enabled** (`y`) | Strong stack canaries across functions with local arrays or address-taken locals (reduces stack buffer overflow exploitation). *(Note: in Linux 4.4 this symbol is `CONFIG_CC_STACKPROTECTOR_STRONG`; renamed to `CONFIG_STACKPROTECTOR_STRONG` in 4.18+.)* |
| `CONFIG_UNMAP_KERNEL_AT_EL0` | **Enabled** (`y`) | Enables KPTI (Kernel Page Table Isolation) on ARM64 to mitigate Meltdown / EL0→EL1 side-channel leaks. |
| `CONFIG_HARDENED_USERCOPY` | **Disabled** (`not set`) | Does not validate object sizes/bounds on `copy_to_user()` / `copy_from_user()`. Tree reports `CONFIG_HAVE_ARCH_HARDENED_USERCOPY=y` and `CONFIG_HAVE_HARDENED_USERCOPY_ALLOCATOR=y`, so support is already present. |
| `CONFIG_FORTIFY_SOURCE` | **Not present** | Not available in stock Linux 4.4 Kconfig (introduced upstream in Linux 4.13); compile-time/runtime bounds checks on `memcpy`/`strcpy` in kernel code are absent unless backported. |
| `CONFIG_RANDOMIZE_BASE` | **Disabled** (`not set`) | Kernel ASLR (KASLR) is off; kernel text/data base address is deterministic across boots. |
| `CONFIG_DEBUG_RODATA` | **Disabled** (`not set`) | Kernel `.text` and `.rodata` mappings are not enforced read-only / non-executable (`W^X` missing for core kernel image). |
| `CONFIG_DEBUG_SET_MODULE_RONX` | **Disabled** (`not set`) | Loadable kernel modules (`.ko`) do not enforce read-only `.rodata` and NX data pages (`CONFIG_MODULES=y` is enabled). |
| `CONFIG_ARM64_PAN` | **Disabled** (`not set`) | Hardware Privileged Access Never (ARMv8.1+) is off (Exynos 8895 uses ARMv8.0 cores). |
| `CONFIG_ARM64_SW_TTBR0_PAN` | **Disabled** (`not set`) | Software PAN emulation (`TTBR0_EL1` switching) is off; kernel code can directly dereference userland pointers without failing. |
| `CONFIG_ARM64_UAO` | **Disabled** (`not set`) | User Access Override (ARMv8.2) is off. |
| `CONFIG_DEFAULT_MMAP_MIN_ADDR` | **Enabled** (`4096`) | Default minimum virtual address for `mmap`; overridden by LSM setting below (`CONFIG_LSM_MMAP_MIN_ADDR=32768`). |
| `CONFIG_COMPAT_BRK` | **Disabled** (`not set`) | Heap randomization is not weakened for legacy binaries. |
| `CONFIG_SLUB` / `CONFIG_SLUB_DEBUG` | **Enabled** (`y`) | Uses SLUB allocator with debug infrastructure compiled in (`CONFIG_SLUB_DEBUG_ON` is `not set`, so heavy runtime poisoning is off by default). |
| `CONFIG_SCHED_STACK_END_CHECK` | **Disabled** (`not set`) | Does not check stack canary magic at the end of task stacks on schedule. |
| `CONFIG_DEBUG_LIST` / `CONFIG_DEBUG_SG` / `CONFIG_DEBUG_CREDENTIALS` / `CONFIG_DEBUG_NOTIFIERS` | **Disabled** (`not set`) | Extra runtime consistency checks on linked lists, scatterlists, credentials, and notifier chains are off. |

### Sandboxing, LSM & Privilege Controls

| Option | Status | Meaning & Security Impact |
| --- | --- | --- |
| `CONFIG_SECURITY` | **Enabled** (`y`) | Linux Security Modules (LSM) framework is enabled. |
| `CONFIG_SECURITY_SELINUX` | **Enabled** (`y`) | SELinux MAC enforcement is compiled in and set as default (`CONFIG_DEFAULT_SECURITY="selinux"`). |
| `CONFIG_SECURITY_SELINUX_DEVELOP` | **Enabled** (`y`) | Allows permissive mode switching (standard for custom/engineering builds; `CONFIG_SECURITY_SELINUX_DISABLE` is `not set`). |
| `CONFIG_SECURITY_NETWORK` | **Enabled** (`y`) | Enables LSM hooks for sockets and networking. |
| `CONFIG_LSM_MMAP_MIN_ADDR` | **Enabled** (`32768`) | Prevents unprivileged processes from mapping low virtual addresses (`< 32 KiB`), mitigating NULL-pointer dereference exploits. |
| `CONFIG_SECCOMP` | **Enabled** (`y`) | Enables secure computing mode for syscall restriction. |
| `CONFIG_SECCOMP_FILTER` | **Enabled** (`y`) | Enables seccomp-BPF syscall filtering (required by Android, Chromium, and container sandboxes). |
| `CONFIG_SECURITY_YAMA` | **Disabled** (`not set`) | Yama LSM (`kernel.yama.ptrace_scope`) is not built; any process with the same UID can `ptrace` sibling processes unless blocked by SELinux. |
| `CONFIG_SECURITY_DMESG_RESTRICT` | **Disabled** (`not set`) | Unprivileged users can read `dmesg` unless `kernel.dmesg_restrict=1` is set at runtime. |
| `CONFIG_USER_NS` | **Disabled** (`not set`) | Unprivileged user namespaces are disabled; significantly shrinks local privilege escalation surface in older 4.4 kernels. |
| `CONFIG_SECURITY_DEFEX` / `CONFIG_SECURITY_DSMS` | **Disabled** (`not set`) | Samsung vendor DEFEX/DSMS restrictions are disabled (expected for rooted/custom kernels). |
| `CONFIG_SECURITYFS` | **Disabled** (`not set`) | `securityfs` virtual filesystem is disabled. |

### Kernel Surface, Attack Vectors & Diagnostics

| Option | Status | Meaning & Security Impact |
| --- | --- | --- |
| `CONFIG_DEVMEM` | **Disabled** (`not set`) | `/dev/mem` physical memory device is completely disabled. |
| `CONFIG_DEVKMEM` | **Disabled** (`not set`) | `/dev/kmem` kernel virtual memory device is completely disabled. |
| `CONFIG_PROC_KCORE` | **Disabled** (`not set`) | `/proc/kcore` live kernel memory image is disabled. |
| `CONFIG_STRICT_DEVMEM` | **Disabled** (`not set`) | N/A while `CONFIG_DEVMEM` is disabled, though should be enabled if `DEVMEM` is ever turned on. |
| `CONFIG_BPF_SYSCALL` | **Enabled** (`y`) | Enables `bpf()` syscall (also `CONFIG_BPF=y`, `CONFIG_BPF_JIT=y`). |
| `CONFIG_BPF_UNPRIV_DEFAULT_OFF` | **Enabled** (`y`) | Compiled with unprivileged BPF default-off support (check runtime `sysctl` below!). |
| `CONFIG_MODULES` | **Enabled** (`y`) | Loadable kernel modules are enabled (`CONFIG_MODULES_USE_ELF_RELA=y`). |
| `CONFIG_KALLSYMS` / `CONFIG_KALLSYMS_ALL` | **Enabled** (`y`) | Exports all kernel symbols in `/proc/kallsyms` (useful for debugging; relies on `kptr_restrict` at runtime to hide addresses from unprivileged users). |
| `CONFIG_PANIC_ON_OOPS` | **Enabled** (`y`) | Kernel panics on Oops (`CONFIG_PANIC_ON_OOPS_VALUE=1`, `CONFIG_PANIC_TIMEOUT=5`) instead of continuing in a corrupted state. |
| `CONFIG_AUDIT` / `CONFIG_AUDITSYSCALL` | **Enabled** (`y`) | Enables kernel auditing and syscall audit hooks. |
| `CONFIG_INTEGRITY` / `CONFIG_INTEGRITY_AUDIT` | **Enabled** (`y`) | Integrity subsystem enabled (`CONFIG_INTEGRITY_SIGNATURE` is `not set`). |
| `CONFIG_KEYS` / `CONFIG_ENCRYPTED_KEYS` | **Enabled** (`y`) | Kernel keyring and encrypted keys enabled. |
| `CONFIG_KSU` | **Enabled** (`y`) | KernelSU root manager integrated via manual hooks (`CONFIG_KSU_MANUAL_HOOK=y`, `CONFIG_KSU_MULTI_MANAGER_SUPPORT=y`, `CONFIG_KSU_DEBUG` is `not set`). |

---

## 2. Live Runtime `sysctl` Snapshot

Measured on the target device (`4.4.302-catgroupmeow-v3.7.12`):

| `sysctl` Key | Current Value | Assessment |
| --- | --- | --- |
| `kernel.kptr_restrict` | `4` | Strong: hides kernel symbol pointers in `/proc/kallsyms` and other interfaces. |
| `kernel.randomize_va_space` | `2` | Strong: full userspace ASLR (stack, `mmap`, VDSO, heap/brk). |
| `kernel.panic_on_oops` | `1` | Good: prevents post-Oops exploitation by halting (`panic = 5` seconds reboot timeout). |
| `kernel.dmesg_restrict` | `0` | Weak: unprivileged processes can inspect kernel ring buffer (`dmesg`) for address/state leaks. |
| `kernel.unprivileged_bpf_disabled` | `0` | Weak: unprivileged `bpf()` syscall is currently allowed at runtime despite `CONFIG_BPF_UNPRIV_DEFAULT_OFF=y` in config (check init scripts overriding it). |
| `kernel.modules_disabled` | `0` | Expected if modules are loaded dynamically after boot; can be locked to `1` once required `.ko` modules are loaded. |
| `kernel.yama.ptrace_scope` | *absent* | Yama LSM is not compiled into the kernel (`# CONFIG_SECURITY_YAMA is not set`). |

---

## 3. Recommendations for the NEXT Kernel Build

> **Important:** The items below describe changes recommended for the **NEXT** kernel build (`v3.7.13+` / future `defconfig`). They are **NOT** all active in the currently released `4.4.302-catgroupmeow-v3.7.12` build.

### High-Priority Kernel Config Targets (Next Build)

| Target Option (Linux 4.4 ARM64) | Current Build Status | Action for Next Build & Notes |
| --- | --- | --- |
| `CONFIG_HARDENED_USERCOPY=y` | Disabled (`not set`) | **Enable in next build.** Architecture & allocator support (`CONFIG_HAVE_ARCH_HARDENED_USERCOPY=y`, `CONFIG_HAVE_HARDENED_USERCOPY_ALLOCATOR=y`) is already present in this 4.4.302 tree. Bounds-checks `copy_to_user`/`copy_from_user` against slab/stack limits. |
| `CONFIG_FORTIFY_SOURCE=y` | Not present in 4.4 Kconfig | **Backport & enable in next build.** Requires backporting upstream Linux 4.13 `FORTIFY_SOURCE` (`include/linux/fortify-string.h` / `lib/string.c`) into the 4.4.302 tree; catches out-of-bounds `memcpy`/`strcpy` at compile time and runtime. |
| `CONFIG_CC_STACKPROTECTOR_STRONG=y` | **Already enabled** (`y`) | **Keep enabled in next build.** *(Note: equivalent to `CONFIG_STACKPROTECTOR_STRONG` in Linux 4.18+.)* |
| `CONFIG_RANDOMIZE_BASE=y` | Disabled (`not set`) | **Enable in next build (if bootloader supports RNG / `kaslr-seed`).** Activates ARM64 KASLR so kernel text/data base addresses are randomized per boot. |
| `CONFIG_SECCOMP_FILTER=y` | **Already enabled** (`y`) | **Keep enabled in next build** alongside `CONFIG_SECCOMP=y`. |
| `CONFIG_SECURITY_YAMA=y` | Disabled (`not set`) | **Enable in next build.** Adds Yama LSM so `kernel.yama.ptrace_scope=1` restricts `ptrace` to descendant processes only. |

### Additional Recommended Hardening (Next Build & Init Scripts)

1. **Enforce Kernel & Module `W^X`:** Enable `CONFIG_DEBUG_RODATA=y` and `CONFIG_DEBUG_SET_MODULE_RONX=y` in the next build so kernel `.text`/`.rodata` and loaded `.ko` sections cannot be both writable and executable.
2. **Enable Software PAN on ARMv8.0 (`Exynos 8895`):** Enable `CONFIG_ARM64_SW_TTBR0_PAN=y` (if supported by the tree/backports) to block direct kernel dereferences of userspace pointers.
3. **Restrict Kernel Logs at Compile Time:** Enable `CONFIG_SECURITY_DMESG_RESTRICT=y` so `kernel.dmesg_restrict=1` is enforced from early boot.
4. **Harden Runtime `sysctl` Defaults:** Ensure init scripts set `kernel.unprivileged_bpf_disabled=1` (and `kernel.dmesg_restrict=1`) instead of leaving unprivileged eBPF enabled (`0`).
5. **Fix `/proc/config.gz` Build Hygiene:** Clean out the stale `4.4.111` config fragment from the build pipeline so `ikconfig` embeds only the single authoritative `4.4.302` configuration.
