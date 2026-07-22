#ifndef __NOVA_H_SUPERCALL
#define __NOVA_H_SUPERCALL

#include <linux/types.h>
#include <linux/uaccess.h>

// IOCTL handler types
typedef int (*nova_ioctl_handler_t)(void __user *arg);
typedef bool (*nova_perm_check_t)(void);

// IOCTL command mapping
struct nova_ioctl_cmd_map {
    unsigned int cmd;
    const char *name;
    nova_ioctl_handler_t handler;
    nova_perm_check_t perm_check; // Permission check function
};

// Install NOVA fd to current process
int nova_install_fd(void);

void nova_supercalls_init(void);
void nova_supercalls_exit(void);
#endif // __NOVA_H_SUPERCALL
