#ifndef __NOVA_H_NOVA_CORE
#define __NOVA_H_NOVA_CORE

#include <linux/init.h>
#include <linux/types.h>

void nova_setuid_hook_init(void);
void nova_setuid_hook_exit(void);

// Handler functions for hook_manager
int nova_handle_setresuid(uid_t old_uid, uid_t new_uid);

#endif
