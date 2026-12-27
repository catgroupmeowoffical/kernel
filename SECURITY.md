# Security Policy

## Supported Versions

Only the current active kernel release is supported with security updates and configuration fixes. Older builds are unsupported and should be upgraded.

| Version | Supported | Notes |
| --- | --- | --- |
| `4.4.302-catgroupmeow-v3.7.12` | :white_check_mark: Yes | Active release for Samsung Galaxy S8 (`dreamlte` / Exynos 8895, `aarch64`) |
| `< 4.4.302-catgroupmeow-v3.7.12` | :x: No | End-of-life; upgrade to the latest release |

---

## Reporting a Vulnerability

**Please do NOT report security vulnerabilities through public GitHub issues, discussions, or pull requests.**

If you discover a security vulnerability in this kernel build, configuration, or repository:

- **How to report:** use GitHub **"Report a vulnerability"** (private security advisory) on this repository — do **not** open a public issue or PR for vulnerabilities
- **Response SLA:** within **72 hours** of receiving your report
- **Contributions:** regular changes go through **pull requests** — the maintainer reviews and merges genuinely good ones (see [`CONTRIBUTING.md`](CONTRIBUTING.md))

### What to Include in Your Report

To help us reproduce and assess the issue quickly, please include:

1. A clear description of the vulnerability and potential security impact (e.g., local privilege escalation, arbitrary kernel read/write, memory corruption, DoS).
2. Kernel version and device environment (`uname -a` and `cat /proc/version`).
3. Relevant kernel configuration flags (from `/proc/config.gz` or `sysctl`, if applicable).
4. Step-by-step reproduction instructions or a minimal proof-of-concept (PoC).
5. Any suggested mitigation or patch, if known.

---

## Disclosure Policy

We follow a coordinated vulnerability disclosure process:

1. **Triage & Acknowledgment:** We will acknowledge your report within **72 hours** and begin verifying the issue.
2. **Assessment & Remediation:** Once confirmed, we will work on a fix or configuration hardening for the next kernel release.
3. **Coordinated Release:** Please keep vulnerability details private until a patched build or mitigation guidance is published, or until a mutually agreed disclosure date has passed.
4. **Credit:** With your permission, we will credit you in the release notes or security advisory once the fix is public.

### Scope Notes

- Out of scope: intentional root access granted by the device owner via KernelSU (`CONFIG_KSU=y`) or third-party KernelSU modules installed by the user.
- In scope: unintended privilege escalation bypassing KernelSU/SELinux policy, memory safety bugs in custom patches/drivers, or insecure kernel build/runtime defaults.

---

## Security Policy & Warranty Disclaimer

This kernel project is licensed under the **GNU General Public License v2.0 (GPLv2)** — see [`COPYING`](./COPYING).

Consistent with the GNU GPLv2 (Sections 11 and 12), this software is distributed in the hope that it will be useful, **WITHOUT ANY WARRANTY**; without even the implied warranty of **MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE**. Users flash custom kernels onto their devices at their own risk.

---

## Additional Resources

- Kernel security configuration audit & hardening roadmap: [`docs/SECURITY-CONFIG.md`](./docs/SECURITY-CONFIG.md)
