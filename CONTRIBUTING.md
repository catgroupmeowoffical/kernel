# Contributing

Changes are accepted through **GitHub pull requests** — fork, branch, PR. The maintainer reviews every PR and merges only the ones that are genuinely good.

## How to propose a change

1. Fork this repository (or create a branch if you have write access):
   ```bash
   git checkout -b my-fix
   ```
2. Make your change. Keep the existing GPLv2 licensing of the tree — do **not** remove or rewrite license/copyright headers.
3. Commit with a clear message (`fix: …`, `feat: …`, `docs: …`).
4. Open a **pull request** against `main` with a short description: *what* changed and *how it was tested*.

## What gets merged

- Fixes/features that build for the target device (`dreamlte`, Exynos 8895, aarch64, gcc 8.x toolchain) — kernel changes must compile with the pinned toolchain
- Driver/DTB-level changes only with a described test on **real hardware**
- Documentation fixes and clarifications
- Code compatible with **GPL-2.0**

## What gets rejected

- Unbuildable or untested changes, formatting-only churn
- New **binary blobs** (`*.fw`, `*.bin`, `*.so`, `*.ko` …) — the tree must stay clean
- Secrets of any kind (tokens, keys) — PRs containing secrets are closed immediately
- License-header removals or non-GPLv2-compatible code

## Security issues

Do **not** open a public PR or issue for security vulnerabilities — use GitHub's **"Report a vulnerability"** (private security advisory) instead. See [`SECURITY.md`](SECURITY.md).
