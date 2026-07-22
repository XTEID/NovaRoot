#ifndef __NOVA_H_KERNEL_COMPAT
#define __NOVA_H_KERNEL_COMPAT

#include <linux/fs.h>
#include <linux/version.h>

extern void nova_seccomp_clear_cache(struct seccomp_filter *filter, int nr);
extern void nova_seccomp_allow_cache(struct seccomp_filter *filter, int nr);

#endif
