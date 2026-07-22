#ifndef __NOVA_H_MANAGER_OBSERVER
#define __NOVA_H_MANAGER_OBSERVER

#ifdef CONFIG_NOVA_DISABLE_MANAGER
static inline int nova_observer_init(void)
{
    return 0;
}

static inline void nova_observer_exit(void)
{
}
#else
int nova_observer_init(void);
void nova_observer_exit(void);
#endif

#endif // __NOVA_H_MANAGER_OBSERVER
