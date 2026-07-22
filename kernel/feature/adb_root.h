#ifndef __NOVA_H_ADB_ROOT
#define __NOVA_H_ADB_ROOT
#include <asm/ptrace.h>

long nova_adb_root_handle_execve(struct pt_regs *regs);

void nova_adb_root_init(void);

void nova_adb_root_exit(void);

#endif
