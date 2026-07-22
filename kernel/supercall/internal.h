#ifndef __NOVA_H_SUPERCALL_INTERNAL
#define __NOVA_H_SUPERCALL_INTERNAL

#include <linux/types.h>
#include <linux/uaccess.h>

bool only_manager(void);
bool only_root(void);
bool manager_or_root(void);
bool always_allow(void);
bool allowed_for_su(void);

long nova_supercall_handle_ioctl(unsigned int cmd, void __user *argp);
void nova_supercall_dump_commands(void);
void nova_supercall_cleanup_state(void);

#endif // __NOVA_H_SUPERCALL_INTERNAL
