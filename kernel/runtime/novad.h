#ifndef __NOVA_H_NOVAD
#define __NOVA_H_NOVAD

#include <asm/syscall.h>

#define NOVAD_PATH "/data/adb/novad"

void nova_novad_init();
void nova_novad_exit();

void nova_execve_hook_novad(const struct pt_regs *regs);
void nova_stop_input_hook_runtime(void);

#endif
