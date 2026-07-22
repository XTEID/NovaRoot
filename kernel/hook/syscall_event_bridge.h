#ifndef __NOVA_H_SYSCALL_EVENT_BRIDGE
#define __NOVA_H_SYSCALL_EVENT_BRIDGE

#include <asm/ptrace.h>

long nova_hook_newfstatat(int orig_nr, const struct pt_regs *regs);
long nova_hook_faccessat(int orig_nr, const struct pt_regs *regs);
long nova_hook_execve(int orig_nr, const struct pt_regs *regs);
long nova_hook_setresuid(int orig_nr, const struct pt_regs *regs);

void nova_stop_novad_execve_hook(void);

#endif // __NOVA_H_SYSCALL_EVENT_BRIDGE
