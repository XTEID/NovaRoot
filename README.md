<div align="center">

# NovaRoot

### Android Kernel-based Root Framework

A kernel-level root solution for Android devices, providing root access through kernel module hooks rather than traditional daemon-based approaches.

[![GitHub](https://img.shields.io/badge/GitHub-XTEID%2FNovaRoot-blue?logo=github)](https://github.com/XTEID/NovaRoot)
[![License](https://img.shields.io/badge/License-GPL--3.0-green?logo=gnu)](LICENSE)
[![UAPI](https://img.shields.io/badge/UAPI-v1-orange)](uapi/)

</div>

---

## 📖 Overview

NovaRoot is a kernel-based root framework for Android, architected similarly to KernelSU. It operates by hooking the Linux kernel to provide root privileges, module management, and SELinux policy patching — all from within the kernel itself.

### Key Features

- **Kernel-level root** — Root access via syscall hooks, not user-space daemons
- **Module system** — Magisk-compatible module format with OverlayFS
- **App profiles** — Per-app root profiles with fine-grained capabilities
- **SELinux patching** — Runtime SELinux policy modification
- **SU logging** — Comprehensive root execution logging
- **Boot image patching** — Patch boot/init_boot images for built-in mode
- **LKM support** — Loadable Kernel Module mode for late-load
- **Magica mode** — ADB-based late-load without boot image modification
- **Multi-arch** — ARM64 and x86_64 support

## 🏗️ Architecture

```
NovaRoot/
├── uapi/              # UAPI headers (kernel ↔ userspace ABI contract)
├── kernel/            # Kernel module (C)
├── userspace/         # Userspace daemon (Rust)
│   ├── novainit/      # Early-init binary (runs before Android init)
│   └── novad/         # Main daemon CLI
├── manager/           # Android Manager app (Kotlin + Compose)
├── js/                # Web UI API bridge (TypeScript)
└── scripts/           # Build & utility scripts
```

### Component Details

| Component | Language | Description |
|-----------|----------|-------------|
| **Kernel module** | C | Syscall hooks, SELinux patching, root escalation, module mounting |
| **novainit** | Rust | Early-init binary that loads `novaroot.ko` before Android init |
| **novad** | Rust | Daemon for module management, su shell, boot patching, profiles |
| **Manager app** | Kotlin | Jetpack Compose UI for managing root, modules, and profiles |
| **JS library** | TypeScript | WebUI API for module-based web interfaces |

## 🚀 Quick Start

### Prerequisites

- Android device with unlockable bootloader
- Kernel source tree (for built-in mode)
- Rust toolchain with `cross` (for userspace)
- Android SDK & NDK (for manager app)
- Clang/LLVM toolchain (for kernel module)

### Build

```bash
# Build userspace daemon
just build_novad

# Build manager APK
just build_manager

# Build kernel module (requires kernel source)
cd kernel && make KDIR=/path/to/kernel/source

# Build for all supported KMIs
cd kernel && ./build-all.sh
```

### Installation

1. **Built-in mode**: Patch boot image with NovaRoot, flash via fastboot
2. **LKM mode**: Load `novaroot.ko` at runtime via Manager app
3. **Magica mode**: Late-load via ADB root (no boot image modification)

## 📁 Module System

NovaRoot supports Magisk-compatible modules:

```
/data/adb/
├── modules/                # Active modules
│   └── {module_id}/
│       ├── module.prop     # Metadata
│       ├── system/         # Overlay files
│       ├── post-fs-data.sh # Post-fs-data script
│       ├── service.sh      # Service script
│       └── sepolicy.rule   # SELinux rules
├── nova/                   # NovaRoot working directory
│   ├── bin/                # Embedded binaries
│   └── module_configs/     # Per-module configs
└── novad                   # Daemon binary
```

## 🔧 Supported Kernel Versions

| KMI | Kernel |
|-----|--------|
| android12-5.10 | 5.10.x (Android 12) |
| android13-5.10 | 5.10.x (Android 13) |
| android13-5.15 | 5.15.x (Android 13) |
| android14-5.15 | 5.15.x (Android 14) |
| android14-6.1 | 6.1.x (Android 14) |
| android15-6.6 | 6.6.x (Android 15) |
| android16-6.12 | 6.12.x (Android 16) |

## 📝 Naming Convention

| KernelSU | NovaRoot |
|----------|----------|
| `KernelSU` | `NovaRoot` |
| `ksu` | `nova` |
| `ksud` | `novad` |
| `ksuinit` | `novainit` |
| `kernelsu.ko` | `novaroot.ko` |
| `CONFIG_KSU` | `CONFIG_NOVA` |
| `me.weishu.kernelsu` | `me.novaroot.app` |

## 📜 License

NovaRoot is licensed under [GPL-3.0](LICENSE).

## 🤝 Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for contribution guidelines.

## ⚠️ Disclaimer

Modifying your device's boot image and kernel carries significant risk. You are solely responsible for any damage to your device. Always create backups before making changes.
