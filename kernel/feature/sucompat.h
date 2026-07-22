#ifndef __NOVA_H_SUCOMPAT
#define __NOVA_H_SUCOMPAT
#include <asm/ptrace.h>
#include <linux/types.h>

extern bool nova_su_compat_enabled;

void nova_sucompat_init(void);
void nova_sucompat_exit(void);

// Handler functions exported for hook_manager
long nova_handle_faccessat_sucompat(int orig_nr, struct pt_regs *regs);
long nova_handle_stat_sucompat(int orig_nr, struct pt_regs *regs);
long nova_handle_execve_sucompat(const char __user **filename_user, int orig_nr, struct pt_regs *regs);

#endif