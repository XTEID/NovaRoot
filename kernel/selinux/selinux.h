#ifndef __NOVA_H_SELINUX
#define __NOVA_H_SELINUX

#include <linux/types.h>
#include <linux/version.h>
#include <linux/cred.h>

#define NOVA_DOMAIN "nova"
#define NOVA_FILE "nova_file"

#define NOVA_CONTEXT "u:r:" NOVA_DOMAIN ":s0"
#define NOVA_FILE_CONTEXT "u:object_r:" NOVA_FILE ":s0"
#define ZYGOTE_CONTEXT "u:r:zygote:s0"
#define INIT_CONTEXT "u:r:init:s0"

void setup_selinux(const char *, struct cred *);

void setenforce(bool);

bool getenforce();

void cache_sid(void);

bool is_task_nova_domain(const struct cred *cred);

bool is_nova_domain();

bool is_zygote(const struct cred *cred);

bool is_init(const struct cred *cred);

void apply_novaroot_rules();

int handle_sepolicy(void __user *user_data, u64 data_len);

void setup_nova_cred();

void escape_to_root_for_adb_root();

extern u32 nova_file_sid;

#endif
