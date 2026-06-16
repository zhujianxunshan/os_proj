#ifndef AOS_FS_H
#define AOS_FS_H

#include "types.h"

void fs_init(void);
int fs_create(const char *path, const char *content);
int fs_read(const char *path, char *buf, u32 max);
int fs_write(const char *path, const char *content);
int fs_delete(const char *path);
void fs_list(const char *path);
int fs_read_at(const char *path, u32 offset, char *buf, u32 max);

#endif
