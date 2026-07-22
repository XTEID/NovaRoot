#ifndef NOVA_FILE_WRAPPER_H
#define NOVA_FILE_WRAPPER_H

#include <linux/file.h>
#include <linux/fs.h>

int nova_install_file_wrapper(int fd);
void nova_file_wrapper_init(void);

#endif // NOVA_FILE_WRAPPER_H
