#ifndef __NOVA_H_MANAGER_IDENTITY
#define __NOVA_H_MANAGER_IDENTITY

#include <linux/cred.h>
#include <linux/types.h>

#define NOVA_INVALID_APPID -1
#define NOVA_PER_USER_RANGE 100000

#ifdef CONFIG_NOVA_DISABLE_MANAGER
static inline bool nova_is_manager_appid_valid()
{
    return true;
}

static inline bool is_manager()
{
    return current_uid().val == 0;
}

static inline bool is_uid_manager(uid_t uid)
{
    return uid == 0;
}

static inline uid_t nova_get_manager_appid()
{
    return 0;
}

static inline void nova_set_manager_appid(uid_t appid)
{
    (void)appid;
}

static inline void nova_invalidate_manager_uid()
{
}
#else
extern uid_t nova_manager_appid; // DO NOT DIRECT USE

static inline bool nova_is_manager_appid_valid()
{
    return nova_manager_appid != NOVA_INVALID_APPID;
}

static inline bool is_manager()
{
    return unlikely(nova_manager_appid == current_uid().val % NOVA_PER_USER_RANGE);
}

static inline bool is_uid_manager(uid_t uid)
{
    return unlikely(nova_manager_appid == uid % NOVA_PER_USER_RANGE);
}

static inline uid_t nova_get_manager_appid()
{
    return nova_manager_appid;
}

static inline void nova_set_manager_appid(uid_t appid)
{
    nova_manager_appid = appid;
}

static inline void nova_invalidate_manager_uid()
{
    nova_manager_appid = NOVA_INVALID_APPID;
}
#endif

#endif // __NOVA_H_MANAGER_IDENTITY
