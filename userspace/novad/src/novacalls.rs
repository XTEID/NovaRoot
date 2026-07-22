#![allow(clippy::unreadable_literal)]
use anyhow::bail;

use crate::nova_uapi;
use std::fs;
use std::os::fd::RawFd;
use std::sync::OnceLock;

// Global driver fd cache
static DRIVER_FD: OnceLock<RawFd> = OnceLock::new();
static INFO_CACHE: OnceLock<nova_uapi::nova_get_info_cmd> = OnceLock::new();

fn scan_driver_fd() -> Option<RawFd> {
    let fd_dir = fs::read_dir("/proc/self/fd").ok()?;

    for entry in fd_dir.flatten() {
        if let Ok(fd_num) = entry.file_name().to_string_lossy().parse::<i32>() {
            let link_path = format!("/proc/self/fd/{fd_num}");
            if let Ok(target) = fs::read_link(&link_path) {
                let target_str = target.to_string_lossy();
                if target_str.contains("[nova_driver]") {
                    return Some(fd_num);
                }
            }
        }
    }

    None
}

// Get cached driver fd
fn init_driver_fd() -> Option<RawFd> {
    let fd = scan_driver_fd();
    if fd.is_none() {
        let mut fd = -1;
        unsafe {
            libc::syscall(
                libc::SYS_reboot,
                nova_uapi::NOVA_INSTALL_MAGIC1,
                nova_uapi::NOVA_INSTALL_MAGIC2,
                0,
                &mut fd,
            );
        };
        if fd >= 0 { Some(fd) } else { None }
    } else {
        fd
    }
}

// ioctl wrapper using libc
fn novactl<T>(request: u32, arg: *mut T) -> std::io::Result<i32> {
    use std::io;

    let fd = *DRIVER_FD.get_or_init(|| init_driver_fd().unwrap_or(-1));
    unsafe {
        let ret = libc::ioctl(fd as libc::c_int, request as i32, arg);
        if ret < 0 {
            Err(io::Error::last_os_error())
        } else {
            Ok(ret)
        }
    }
}

// API implementations
pub fn get_info() -> nova_uapi::nova_get_info_cmd {
    *INFO_CACHE.get_or_init(|| {
        let mut cmd = nova_uapi::nova_get_info_cmd {
            version: 0,
            flags: 0,
            features: 0,
            uapi_version: 0,
        };
        if novactl(nova_uapi::NOVA_IOCTL_GET_INFO, &raw mut cmd).is_err() {
            let _ = novactl(nova_uapi::NOVA_IOCTL_GET_INFO_LEGACY, &raw mut cmd);
        }
        cmd
    })
}

pub fn get_version() -> i32 {
    get_info().version as i32
}

pub fn is_late_load() -> bool {
    get_info().flags & nova_uapi::NOVA_GET_INFO_FLAG_LATE_LOAD != 0
}

pub fn is_lkm() -> bool {
    get_info().flags & nova_uapi::NOVA_GET_INFO_FLAG_LKM != 0
}

pub const fn uapi_version() -> u32 {
    nova_uapi::NOVA_UAPI_VERSION
}

pub fn runtime_mode() -> &'static str {
    if is_late_load() {
        "late-load"
    } else if is_lkm() {
        "lkm"
    } else {
        "built-in"
    }
}

pub fn ensure_uapi_version_matched() -> anyhow::Result<()> {
    let kernel_uapi = get_info().uapi_version;
    let userspace_uapi = uapi_version();
    if kernel_uapi != userspace_uapi {
        bail!(
            "UAPI version mismatch: kernel={kernel_uapi}, novad={userspace_uapi}. Please update NovaRoot!"
        );
    }
    Ok(())
}

pub fn grant_root() -> std::io::Result<()> {
    novactl(nova_uapi::NOVA_IOCTL_GRANT_ROOT, std::ptr::null_mut::<u8>())?;
    Ok(())
}

fn report_event(event: u32) {
    let mut cmd = nova_uapi::nova_report_event_cmd { event };
    let _ = novactl(nova_uapi::NOVA_IOCTL_REPORT_EVENT, &raw mut cmd);
}

pub fn report_post_fs_data() {
    report_event(nova_uapi::EVENT_POST_FS_DATA);
}

pub fn report_boot_complete() {
    report_event(nova_uapi::EVENT_BOOT_COMPLETED);
}

pub fn report_module_mounted() {
    report_event(nova_uapi::EVENT_MODULE_MOUNTED);
}

pub fn check_kernel_safemode() -> bool {
    let mut cmd = nova_uapi::nova_check_safemode_cmd { in_safe_mode: 0 };
    let _ = novactl(nova_uapi::NOVA_IOCTL_CHECK_SAFEMODE, &raw mut cmd);
    cmd.in_safe_mode != 0
}

pub fn set_sepolicy(payload: *const u8, payload_len: u64) -> std::io::Result<i32> {
    let mut ioctl_cmd = crate::nova_uapi::nova_set_sepolicy_cmd {
        data_len: payload_len,
        data: payload as u64,
    };

    novactl(nova_uapi::NOVA_IOCTL_SET_SEPOLICY, &raw mut ioctl_cmd)
}

/// Get feature value and support status from kernel
/// Returns (value, supported)
pub fn get_feature(feature_id: u32) -> std::io::Result<(u64, bool)> {
    let mut cmd = nova_uapi::nova_get_feature_cmd {
        feature_id,
        value: 0,
        supported: 0,
    };
    novactl(nova_uapi::NOVA_IOCTL_GET_FEATURE, &raw mut cmd)?;
    Ok((cmd.value, cmd.supported != 0))
}

/// Set feature value in kernel
pub fn set_feature(feature_id: u32, value: u64) -> std::io::Result<()> {
    let mut cmd = nova_uapi::nova_set_feature_cmd { feature_id, value };
    novactl(nova_uapi::NOVA_IOCTL_SET_FEATURE, &raw mut cmd)?;
    Ok(())
}

pub fn get_wrapped_fd(fd: RawFd) -> std::io::Result<RawFd> {
    let mut cmd = nova_uapi::nova_get_wrapper_fd_cmd {
        fd: fd as u32,
        flags: 0,
    };
    let result = novactl(nova_uapi::NOVA_IOCTL_GET_WRAPPER_FD, &raw mut cmd)?;
    Ok(result)
}

pub fn get_sulog_fd() -> std::io::Result<RawFd> {
    let mut cmd = nova_uapi::nova_get_sulog_fd_cmd { flags: 0 };
    let result = novactl(nova_uapi::NOVA_IOCTL_GET_SULOG_FD, &raw mut cmd)?;
    Ok(result)
}

/// Get mark status for a process (pid=0 returns total marked count)
pub fn mark_get(pid: i32) -> std::io::Result<u32> {
    let mut cmd = nova_uapi::nova_manage_mark_cmd {
        operation: nova_uapi::NOVA_MARK_GET,
        pid,
        result: 0,
    };
    novactl(nova_uapi::NOVA_IOCTL_MANAGE_MARK, &raw mut cmd)?;
    Ok(cmd.result)
}

/// Mark a process (pid=0 marks all processes)
pub fn mark_set(pid: i32) -> std::io::Result<()> {
    let mut cmd = nova_uapi::nova_manage_mark_cmd {
        operation: nova_uapi::NOVA_MARK_MARK,
        pid,
        result: 0,
    };
    novactl(nova_uapi::NOVA_IOCTL_MANAGE_MARK, &raw mut cmd)?;
    Ok(())
}

/// Unmark a process (pid=0 unmarks all processes)
pub fn mark_unset(pid: i32) -> std::io::Result<()> {
    let mut cmd = nova_uapi::nova_manage_mark_cmd {
        operation: nova_uapi::NOVA_MARK_UNMARK,
        pid,
        result: 0,
    };
    novactl(nova_uapi::NOVA_IOCTL_MANAGE_MARK, &raw mut cmd)?;
    Ok(())
}

/// Refresh mark for all running processes
pub fn mark_refresh() -> std::io::Result<()> {
    let mut cmd = nova_uapi::nova_manage_mark_cmd {
        operation: nova_uapi::NOVA_MARK_REFRESH,
        pid: 0,
        result: 0,
    };
    novactl(nova_uapi::NOVA_IOCTL_MANAGE_MARK, &raw mut cmd)?;
    Ok(())
}

pub fn nuke_ext4_sysfs(mnt: &str) -> anyhow::Result<()> {
    let c_mnt = std::ffi::CString::new(mnt)?;
    let mut ioctl_cmd = nova_uapi::nova_nuke_ext4_sysfs_cmd {
        arg: c_mnt.as_ptr() as u64,
    };
    novactl(nova_uapi::NOVA_IOCTL_NUKE_EXT4_SYSFS, &raw mut ioctl_cmd)?;
    Ok(())
}

/// Wipe all entries from umount list
pub fn umount_list_wipe() -> std::io::Result<()> {
    let mut cmd = nova_uapi::nova_add_try_umount_cmd {
        arg: 0,
        flags: 0,
        mode: nova_uapi::NOVA_UMOUNT_WIPE,
    };
    novactl(nova_uapi::NOVA_IOCTL_ADD_TRY_UMOUNT, &raw mut cmd)?;
    Ok(())
}

/// Add mount point to umount list
pub fn umount_list_add(path: &str, flags: u32) -> anyhow::Result<()> {
    let c_path = std::ffi::CString::new(path)?;
    let mut cmd = nova_uapi::nova_add_try_umount_cmd {
        arg: c_path.as_ptr() as u64,
        flags,
        mode: nova_uapi::NOVA_UMOUNT_ADD,
    };
    novactl(nova_uapi::NOVA_IOCTL_ADD_TRY_UMOUNT, &raw mut cmd)?;
    Ok(())
}

/// Delete mount point from umount list
pub fn umount_list_del(path: &str) -> anyhow::Result<()> {
    let c_path = std::ffi::CString::new(path)?;
    let mut cmd = nova_uapi::nova_add_try_umount_cmd {
        arg: c_path.as_ptr() as u64,
        flags: 0,
        mode: nova_uapi::NOVA_UMOUNT_DEL,
    };
    novactl(nova_uapi::NOVA_IOCTL_ADD_TRY_UMOUNT, &raw mut cmd)?;
    Ok(())
}

/// Set current process's process group to init_group (pgid = 0)
pub fn set_init_pgrp() -> std::io::Result<()> {
    novactl(
        nova_uapi::NOVA_IOCTL_SET_INIT_PGRP,
        std::ptr::null_mut::<u8>(),
    )?;
    Ok(())
}

pub fn set_nova_no_new_privs() -> anyhow::Result<()> {
    let result = novactl(
        nova_uapi::NOVA_IOCTL_DISABLE_ESCAPE_TO_ROOT,
        std::ptr::null_mut::<u8>(),
    )?;
    if result != 0 {
        bail!("unexpected result: {result}");
    }
    Ok(())
}
