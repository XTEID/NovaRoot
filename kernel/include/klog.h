#ifndef __NOVA_H_KLOG
#define __NOVA_H_KLOG

#include <linux/printk.h>

#ifdef pr_fmt
#undef pr_fmt
#define pr_fmt(fmt) "NovaRoot: " fmt
#endif

#endif
