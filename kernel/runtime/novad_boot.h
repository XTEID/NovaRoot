#ifndef __NOVA_H_NOVAD_BOOT
#define __NOVA_H_NOVAD_BOOT

#include <linux/types.h>

void on_post_fs_data(void);
void on_module_mounted(void);
void on_boot_completed(void);

bool nova_is_safe_mode(void);

int nuke_ext4_sysfs(const char *mnt);

extern bool nova_module_mounted;
extern bool nova_boot_completed;

#endif // __NOVA_H_NOVAD_BOOT
