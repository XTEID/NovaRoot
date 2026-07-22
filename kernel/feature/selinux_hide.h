#ifndef __NOVA_H_SELINUX_HIDE
#define __NOVA_H_SELINUX_HIDE

void nova_selinux_hide_init();
void nova_selinux_hide_exit();
void nova_selinux_hide_drop_backup_if_unused();
void nova_selinux_hide_handle_second_stage();
void nova_selinux_hide_handle_post_fs_data();

#endif
