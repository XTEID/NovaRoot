#ifndef __NOVA_H_FEATURE
#define __NOVA_H_FEATURE

#include <linux/types.h>
#include "uapi/feature.h" // IWYU pragma: keep

typedef int (*nova_feature_get_t)(u64 *value);
typedef int (*nova_feature_set_t)(u64 value);

struct nova_feature_handler {
    u32 feature_id;
    const char *name;
    nova_feature_get_t get_handler;
    nova_feature_set_t set_handler;
};

int nova_register_feature_handler(const struct nova_feature_handler *handler);

int nova_unregister_feature_handler(u32 feature_id);

int nova_get_feature(u32 feature_id, u64 *value, bool *supported);

int nova_set_feature(u32 feature_id, u64 value);

void nova_feature_init(void);

void nova_feature_exit(void);

#endif // __NOVA_H_FEATURE
