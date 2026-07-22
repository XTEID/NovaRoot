#ifndef __NOVA_H_SULOG_EVENT
#define __NOVA_H_SULOG_EVENT

#include <linux/compiler_types.h>
#include <linux/gfp.h>
#include <linux/types.h>
#include "uapi/sulog.h" // IWYU pragma: keep

struct nova_event_queue;
struct nova_sulog_pending_event;

int nova_sulog_events_init(void);
void nova_sulog_events_exit(void);

struct nova_sulog_pending_event *nova_sulog_capture_root_execve(const char __user *filename_user,
                                                              const char __user *const __user *argv_user, gfp_t gfp);
struct nova_sulog_pending_event *nova_sulog_capture_sucompat(const char __user *filename_user,
                                                           const char __user *const __user *argv_user, gfp_t gfp);
void nova_sulog_emit_pending(struct nova_sulog_pending_event *pending, int retval, gfp_t gfp);
int nova_sulog_emit_grant_root(int retval, __u32 uid, __u32 euid, gfp_t gfp);

struct nova_event_queue *nova_sulog_get_queue(void);

#endif
