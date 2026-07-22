# NovaRoot Changelog

All notable changes to NovaRoot will be documented in this file.

## [Unreleased]

### Added
- Initial project structure
- UAPI headers (v1): nova.h, supercall.h, app_profile.h, feature.h, selinux.h, sulog.h
- Kernel module with syscall hooks (arm64, x86_64)
- Userspace daemon (novad) with full CLI
- Early-init binary (novainit)
- Android Manager app (Jetpack Compose)
- JS WebUI library
- CI/CD pipelines (13 workflows)
- Boot image patching support
- LKM late-load mode
- Magica (ADB-based) late-load mode
- SU logging daemon
- SELinux policy patching
- Module system (Magisk-compatible)
- Metamodule system
- App profiles with per-app SELinux domains
- Feature flags: su_compat, kernel_umount, sulog, adb_root, selinux_hide

### Supported KMIs
- android12-5.10
- android13-5.10
- android13-5.15
- android14-5.15
- android14-6.1
- android15-6.6
- android16-6.12
