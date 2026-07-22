#include <linux/cache.h>
#include <linux/compiler_types.h>

#include "feature/sulog.h"
#include "klog.h" // IWYU pragma: keep
#include "policy/feature.h"
#include "sulog/event.h"
#include "sulog/fd.h"

static bool nova_sulog_enabled __read_mostly = false;

static int sulog_feature_get(u64 *value)
{
    *value = nova_sulog_enabled ? 1 : 0;
    return 0;
}

static int sulog_feature_set(u64 value)
{
    bool enable = value != 0;

    nova_sulog_enabled = enable;
    pr_info("sulog: set to %d\n", enable);
    return 0;
}

static const struct nova_feature_handler sulog_handler = {
    .feature_id = NOVA_FEATURE_SULOG,
    .name = "sulog",
    .get_handler = sulog_feature_get,
    .set_handler = sulog_feature_set,
};

bool nova_sulog_is_enabled(void)
{
    return nova_sulog_enabled;
}

void __init nova_sulog_init(void)
{
    int ret;

    nova_sulog_enabled = false;

    ret = nova_register_feature_handler(&sulog_handler);
    if (ret) {
        pr_err("Failed to register sulog feature handler\n");
        return;
    }

    ret = nova_sulog_events_init();
    if (ret) {
        pr_err("Failed to initialize sulog events: %d\n", ret);
        nova_unregister_feature_handler(NOVA_FEATURE_SULOG);
        return;
    }

    nova_sulog_fd_init();
}

void __exit nova_sulog_exit(void)
{
    nova_sulog_fd_exit();
    nova_sulog_events_exit();
    nova_unregister_feature_handler(NOVA_FEATURE_SULOG);
}
