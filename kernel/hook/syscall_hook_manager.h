#ifndef __NOVA_H_HOOK_MANAGER
#define __NOVA_H_HOOK_MANAGER

#include <asm/ptrace.h>

// Hook manager initialization and cleanup
void nova_syscall_hook_manager_init(void);
void nova_syscall_hook_manager_exit(void);

#endif
