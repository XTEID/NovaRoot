#ifndef __NOVA_SU_MOUNT_NS_H
#define __NOVA_SU_MOUNT_NS_H

#include <linux/types.h>

#define NOVA_NS_INHERITED 0
#define NOVA_NS_GLOBAL 1
#define NOVA_NS_INDIVIDUAL 2

struct nova_mns_tw {
    struct callback_head cb;
    int32_t ns_mode;
};

void setup_mount_ns(int32_t ns_mode);

#endif
