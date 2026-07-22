# Contributing to NovaRoot

Thank you for your interest in contributing to NovaRoot! This document outlines the process for contributing to the project.

## 📋 Prerequisites

- Rust toolchain (stable, with `cross` for Android cross-compilation)
- Android SDK & NDK
- Clang/LLVM toolchain
- Linux kernel source tree (for kernel module development)
- Basic familiarity with Android root frameworks

## 🛠️ Development Setup

```bash
# Clone the repository
git clone https://github.com/XTEID/NovaRoot.git
cd NovaRoot

# Setup Cargo config for Android cross-compilation
python3 scripts/setup_cargo_config.py

# Verify UAPI headers compile
gcc -c -x c -I. uapi/nova.h -o /dev/null

# Check Rust formatting
cargo fmt --check

# Run clippy
just clippy
```

## 📝 Code Style

### Rust (Userspace)

- Run `cargo fmt` before committing
- Resolve all `cargo clippy` warnings
- Follow edition 2024 conventions
- Use `#[cfg(target_os = "android")]` for Android-only code

### C (Kernel Module)

- Run `clang-format` before committing:
  ```bash
  cd kernel && make format
  ```
- Follow Linux kernel coding style
- Use `nova_` prefix for all public symbols
- Use `NOVA_` prefix for all macros and constants

### Kotlin (Manager App)

- Follow Jetpack Compose best practices
- Use `me.novaroot.app` package
- Maintain Material 3 and Miuix UI variants

## 🔄 Pull Request Process

1. **Fork** the repository and create your branch from `main`
2. **Commit** with clear, descriptive messages:
   - Format: `component: brief description`
   - Components: `kernel`, `novad`, `novainit`, `manager`, `js`, `ci`, `docs`
   - Example: `novad: fix module install race condition`
3. **Test** your changes:
   - Rust: `cargo build --target aarch64-linux-android --release`
   - Kernel: `make -C $KDIR M=$PWD modules`
   - Manager: `cd manager && ./gradlew aDebug`
4. **Document** any new features or API changes
5. **Squash** commits before merging

## 🐛 Bug Reports

Use the appropriate issue template:

- **Bug Report**: For functional bugs
- **Feature Request**: For new features
- **Build Issue**: For compilation/build problems

Include:
- Device model and Android version
- Kernel version and KMI
- NovaRoot version (`novad --version`)
- Runtime mode (built-in / LKM / late-load)
- Logs (`/data/adb/nova/log/`)

## 📦 Release Process

1. Version code: `30000 + git_commit_count`
2. Version name: `git describe --tags --always`
3. Tags follow semantic versioning: `v1.0.0`
4. Releases include:
   - Manager APK
   - Prebuilt kernel modules (per KMI)
   - novad binary

## 🏗️ Architecture Decisions

When proposing changes that affect the kernel ↔ userspace ABI:

1. Update UAPI headers in `uapi/`
2. Increment `NOVA_UAPI_VERSION` in `uapi/supercall.h`
3. Update both kernel and userspace implementations
4. Document the change in commit message

## 📄 License

By contributing, you agree that your contributions will be licensed under the GPL-3.0 License.
