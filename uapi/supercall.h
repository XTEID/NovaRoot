#ifndef __NOVA_UAPI_SUPERCALL_H
#define __NOVA_UAPI_SUPERCALL_H

#include <linux/ioctl.h>
#include <linux/types.h>

#include "uapi/app_profile.h"

/* UAPI version — increment on breaking changes to the kernel↔userspace ABI */
static const __u32 NOVA_UAPI_VERSION = 1;

/* Magic numbers for reboot hook to install driver fd */
static const __u32 NOVA_INSTALL_MAGIC1 = 0xDEADBEEF;
static const __u32 NOVA_INSTALL_MAGIC2 = 0xBEEFFEED;

struct nova_become_daemon_cmd {
	__u8 token[65]; /* Input: daemon token (null-terminated) */
};

static const __u32 EVENT_POST_FS_DATA = 1;
static const __u32 EVENT_BOOT_COMPLETED = 2;
static const __u32 EVENT_MODULE_MOUNTED = 3;

static const __u32 NOVA_GET_INFO_FLAG_LKM = (1U << 0);
static const __u32 NOVA_GET_INFO_FLAG_MANAGER = (1U << 1);
static const __u32 NOVA_GET_INFO_FLAG_LATE_LOAD = (1U << 2);
static const __u32 NOVA_GET_INFO_FLAG_PR_BUILD = (1U << 3);

struct nova_get_info_cmd {
	__u32 version;       /* Output: NOVA_VERSION */
	__u32 flags;         /* Output: NOVA_GET_INFO_FLAG_* bits */
	__u32 features;      /* Output: max feature ID supported */
	__u32 uapi_version;  /* Output: NOVA_UAPI_VERSION */
};

struct nova_get_info_legacy_cmd {
	__u32 version;   /* Output: NOVA_VERSION */
	__u32 flags;      /* Output: NOVA_GET_INFO_FLAG_* bits */
	__u32 features;   /* Output: max feature ID supported */
};

struct nova_report_event_cmd {
	__u32 event; /* Input: EVENT_POST_FS_DATA, EVENT_BOOT_COMPLETED, etc. */
};

struct nova_set_sepolicy_cmd {
	__u64 data_len;        /* Input: bytes of serialized command payload */
	__aligned_u64 data;    /* Input: pointer to serialized payload */
};

struct nova_sepolicy_cmd_hdr {
	__u32 cmd;    /* Input: command type, CMD_* */
	__u32 subcmd; /* Input: command subtype */
};
/*
 * After each nova_sepolicy_cmd_hdr, command arguments are encoded sequentially as:
 * [u32 len][len bytes][\0], where len excludes the trailing '\0'.
 * len == 0 represents ALL.
 * Argument count is derived from cmd:
 * NOVA_SEPOLICY_CMD_NORMAL_PERM=4, NOVA_SEPOLICY_CMD_XPERM=5,
 * NOVA_SEPOLICY_CMD_TYPE_STATE=1, NOVA_SEPOLICY_CMD_TYPE=2,
 * NOVA_SEPOLICY_CMD_TYPE_ATTR=2, NOVA_SEPOLICY_CMD_ATTR=1,
 * NOVA_SEPOLICY_CMD_TYPE_TRANSITION=5, NOVA_SEPOLICY_CMD_TYPE_CHANGE=4,
 * NOVA_SEPOLICY_CMD_GENFSCON=3.
 */

struct nova_check_safemode_cmd {
	__u8 in_safe_mode; /* Output: true if in safe mode, false otherwise */
};

/* deprecated */
struct nova_get_allow_list_cmd {
	__u32 uids[128]; /* Output: array of allowed/denied UIDs */
	__u32 count;     /* Output: number of UIDs in array */
	__u8 allow;      /* Input: true for allow list, false for deny list */
};

struct nova_new_get_allow_list_cmd {
	__u16 count;        /* Input / Output: number of UIDs in array */
	__u16 total_count;  /* Output: total number of UIDs in requested list */
	__u32 uids[0];      /* Output: array of allowed/denied UIDs */
};

struct nova_uid_granted_root_cmd {
	__u32 uid;     /* Input: target UID to check */
	__u8 granted;  /* Output: true if granted, false otherwise */
};

struct nova_uid_should_umount_cmd {
	__u32 uid;          /* Input: target UID to check */
	__u8 should_umount; /* Output: true if should umount, false otherwise */
};

struct nova_get_manager_appid_cmd {
	__u32 appid; /* Output: manager app id */
};

struct nova_get_app_profile_cmd {
	struct app_profile profile; /* Input/Output: app profile structure */
};

struct nova_set_app_profile_cmd {
	struct app_profile profile; /* Input: app profile structure */
};

struct nova_get_feature_cmd {
	__u32 feature_id; /* Input: feature ID (enum nova_feature_id) */
	__u64 value;       /* Output: feature value/state */
	__u8 supported;    /* Output: true if feature is supported, false otherwise */
};

struct nova_set_feature_cmd {
	__u32 feature_id; /* Input: feature ID (enum nova_feature_id) */
	__u64 value;       /* Input: feature value/state to set */
};

struct nova_get_wrapper_fd_cmd {
	__u32 fd;    /* Input: userspace fd */
	__u32 flags; /* Input: flags of userspace fd */
};

struct nova_manage_mark_cmd {
	__u32 operation; /* Input: NOVA_MARK_* */
	__s32 pid;       /* Input: target pid (0 for all processes) */
	__u32 result;    /* Output: for get operation - mark status or reg_count */
};

static const __u32 NOVA_MARK_GET = 1;
static const __u32 NOVA_MARK_MARK = 2;
static const __u32 NOVA_MARK_UNMARK = 3;
static const __u32 NOVA_MARK_REFRESH = 4;

struct nova_nuke_ext4_sysfs_cmd {
	__aligned_u64 arg; /* Input: mnt pointer */
};

struct nova_add_try_umount_cmd {
	__aligned_u64 arg; /* char ptr, this is the mountpoint */
	__u32 flags;       /* this is the flag we use for it */
	__u8 mode;         /* denotes what to do with it 0:wipe_list 1:add_to_list 2:delete_entry */
};

struct nova_get_sulog_fd_cmd {
	__u32 flags; /* Input: reserved for future use, must be 0 */
};

static const __u8 NOVA_UMOUNT_WIPE = 0; /* ignore everything and wipe list */
static const __u8 NOVA_UMOUNT_ADD = 1;  /* add entry (path + flags) */
static const __u8 NOVA_UMOUNT_DEL = 2;  /* delete entry, strcmp */

/* IOCTL command definitions — type char 'N' (0x4E) */
static const __u32 NOVA_IOCTL_GRANT_ROOT = _IOC(_IOC_NONE, 'N', 1, 0);
static const __u32 NOVA_IOCTL_GET_INFO = _IOR('N', 2, struct nova_get_info_cmd);
/* deprecated */
static const __u32 NOVA_IOCTL_GET_INFO_LEGACY = _IOC(_IOC_READ, 'N', 2, 0);
static const __u32 NOVA_IOCTL_REPORT_EVENT = _IOC(_IOC_WRITE, 'N', 3, 0);
static const __u32 NOVA_IOCTL_SET_SEPOLICY = _IOC(_IOC_READ | _IOC_WRITE, 'N', 4, 0);
static const __u32 NOVA_IOCTL_CHECK_SAFEMODE = _IOC(_IOC_READ, 'N', 5, 0);
/* deprecated */
static const __u32 NOVA_IOCTL_GET_ALLOW_LIST = _IOC(_IOC_READ | _IOC_WRITE, 'N', 6, 0);
/* deprecated */
static const __u32 NOVA_IOCTL_GET_DENY_LIST = _IOC(_IOC_READ | _IOC_WRITE, 'N', 7, 0);
static const __u32 NOVA_IOCTL_NEW_GET_ALLOW_LIST = _IOWR('N', 6, struct nova_new_get_allow_list_cmd);
static const __u32 NOVA_IOCTL_NEW_GET_DENY_LIST = _IOWR('N', 7, struct nova_new_get_allow_list_cmd);
static const __u32 NOVA_IOCTL_UID_GRANTED_ROOT = _IOC(_IOC_READ | _IOC_WRITE, 'N', 8, 0);
static const __u32 NOVA_IOCTL_UID_SHOULD_UMOUNT = _IOC(_IOC_READ | _IOC_WRITE, 'N', 9, 0);
static const __u32 NOVA_IOCTL_GET_MANAGER_APPID = _IOC(_IOC_READ, 'N', 10, 0);
static const __u32 NOVA_IOCTL_GET_APP_PROFILE = _IOC(_IOC_READ | _IOC_WRITE, 'N', 11, 0);
static const __u32 NOVA_IOCTL_SET_APP_PROFILE = _IOC(_IOC_WRITE, 'N', 12, 0);
static const __u32 NOVA_IOCTL_GET_FEATURE = _IOC(_IOC_READ | _IOC_WRITE, 'N', 13, 0);
static const __u32 NOVA_IOCTL_SET_FEATURE = _IOC(_IOC_WRITE, 'N', 14, 0);
static const __u32 NOVA_IOCTL_GET_WRAPPER_FD = _IOC(_IOC_WRITE, 'N', 15, 0);
static const __u32 NOVA_IOCTL_MANAGE_MARK = _IOC(_IOC_READ | _IOC_WRITE, 'N', 16, 0);
static const __u32 NOVA_IOCTL_NUKE_EXT4_SYSFS = _IOC(_IOC_WRITE, 'N', 17, 0);
static const __u32 NOVA_IOCTL_ADD_TRY_UMOUNT = _IOC(_IOC_WRITE, 'N', 18, 0);
static const __u32 NOVA_IOCTL_SET_INIT_PGRP = _IO('N', 19);
static const __u32 NOVA_IOCTL_GET_SULOG_FD = _IOW('N', 20, struct nova_get_sulog_fd_cmd);
static const __u32 NOVA_IOCTL_DISABLE_ESCAPE_TO_ROOT = _IO('N', 21);

#endif
