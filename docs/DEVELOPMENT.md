# NovaRoot Development Guide

## Architecture Overview

NovaRoot consists of four major components that work together to provide kernel-based root access on Android.

### 1. Kernel Module (`kernel/`)

The kernel module is the core of NovaRoot. It hooks into the Linux kernel to intercept syscalls and provide root privileges.

**Key subsystems:**

- **Supercall** — IOCTL-based communication channel between userspace and kernel
- **Syscall hooks** — Hook `setuid`, `execve`, and other syscalls for root escalation
- **SELinux** — Runtime SELinux policy patching (allow/deny/type_transition etc.)
- **Policy** — UID-based allowlist and per-app profiles
- **Manager detection** — APK signature verification for manager app authentication
- **Features** — su_compat, kernel_umount, sulog, adb_root, selinux_hide

### 2. Userspace Daemon (`userspace/`)

#### novainit (`userspace/novainit/`)

Early-init binary that runs as PID 1 before Android init:

```
Boot → novainit (PID 1)
  → setup kmsg logging
  → mount /proc, /sys
  → load novaroot.ko via init_module()
  → execve /init (Android init)
```

#### novad (`userspace/novad/`)

Main daemon with CLI for all root management:

```
novad post-fs-data    # Module mounting, sepolicy, scripts
novad services        # Service-stage scripts
novad boot-complete   # Boot completed scripts
novad late-load       # LKM late-load mode
novad module install  # Install module from ZIP
novad su              # Root shell (Magisk-compatible)
```

### 3. Manager App (`manager/`)

Android app built with Jetpack Compose:

- **Home** — Kernel status, version, install
- **SuperUser** — Per-app root grant management
- **Module** — Module list, install/enable/disable
- **Settings** — General settings, profiles, templates

### 4. JS Library (`js/`)

TypeScript API for module-based WebUI:

```javascript
nova.exec("ls /data");
nova.module.list();
nova.toast("Hello!");
```

## Boot Modes

### Built-in (Boot Image Patch)

```
Boot → novainit (PID 1) → load novaroot.ko → exec /init
  → post-fs-data: novad post-fs-data
  → service: novad services
  → boot-complete: novad boot-complete
```

### LKM (Loadable Kernel Module)

```
Boot → normal Android init → boot completes
  → Manager triggers: novad late-load
    → load novaroot.ko from embedded assets
    → run all init stages
```

### Magica (ADB-based)

```
Boot → normal → boot completes
  → Manager triggers: novad late-load --magica
    → enable ADB root via resetprop
    → connect via ADB TCP
    → execute late-load via adb shell
```

## Kernel Communication

Userspace communicates with the kernel module via IOCTL on a special driver FD:

1. Obtain driver FD: `reboot(NOVA_INSTALL_MAGIC1, NOVA_INSTALL_MAGIC2, 0, &fd)`
2. Cache FD in `OnceLock<RawFd>`
3. Issue IOCTL commands: `ioctl(fd, NOVA_IOCTL_*, &cmd)`

## SELinux Policy Patching

SELinux rules are parsed in userspace and sent to kernel in batches:

```
allow { source1 source2 } target class { perm1 perm2 }
↓ (nom parser + bracket expansion)
↓ (serialization to binary)
[cmd][subcmd][sepol1][sepol2]...[sepolN]
↓ (single ioctl call)
kernel applies all atomic statements
```

## Debugging

### Kernel logs

```bash
dmesg | grep -i nova
```

### novad logs

```bash
cat /data/adb/nova/log/novad.log
```

### SU logs

```bash
cat /data/adb/nova/log/sulog.log
```

### Boot logs

```bash
cat /data/adb/nova/log/logcat.log
cat /data/adb/nova/log/dmesg.log
```
