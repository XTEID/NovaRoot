#ifndef __NOVA_H_SULOG
#define __NOVA_H_SULOG

#include <linux/types.h>

bool nova_sulog_is_enabled(void);
void nova_sulog_init(void);
void nova_sulog_exit(void);

#endif
