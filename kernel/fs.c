#include "fs.h"
#include "console.h"
#include "memory.h"
#include "util.h"

#define MAX_FILES 128
#define MAX_PATH 64
#define FILE_DATA_MAX 65536

typedef struct {
    int used;
    char path[MAX_PATH];
    char *data;
    u32 size;
    u32 cap;
} file_t;

static file_t files[MAX_FILES];

void fs_init(void) {
    memset(files, 0, sizeof(files));
    fs_create("/bin/hello", "hello from user program\n");
    fs_create("/bin/echo", "echo user program\n");
    fs_create("/etc/motd", "AOS RAMFS ready\n");
    fs_create("/home/readme", "type help for commands\n");
}

static file_t *find(const char *path) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used && strcmp(files[i].path, path) == 0) return &files[i];
    }
    return NULL;
}

int fs_create(const char *path, const char *content) {
    if (find(path)) return 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (!files[i].used) {
            files[i].used = 1;
            strncpy(files[i].path, path, MAX_PATH - 1);
            files[i].cap = FILE_DATA_MAX;
            files[i].data = kmalloc(FILE_DATA_MAX);
            if (!files[i].data) {
                memset(&files[i], 0, sizeof(files[i]));
                return 0;
            }
            files[i].data[0] = 0;
            if (content) fs_write(path, content);
            return 1;
        }
    }
    return 0;
}

int fs_read(const char *path, char *buf, u32 max) {
    file_t *f = find(path);
    if (!f) return -1;
    u32 n = f->size < max - 1 ? f->size : max - 1;
    memcpy(buf, f->data, n);
    buf[n] = 0;
    return (int)n;
}

int fs_read_at(const char *path, u32 offset, char *buf, u32 max) {
    file_t *f = find(path);
    if (!f || max == 0) return -1;
    if (offset >= f->size) {
        buf[0] = 0;
        return 0;
    }
    u32 remain = f->size - offset;
    u32 n = remain < max - 1 ? remain : max - 1;
    memcpy(buf, f->data + offset, n);
    buf[n] = 0;
    return (int)n;
}

int fs_write(const char *path, const char *content) {
    file_t *f = find(path);
    if (!f) {
        if (!fs_create(path, content)) return -1;
        f = find(path);
    }
    u32 n = strlen(content);
    if (n >= f->cap) n = f->cap - 1;
    memcpy(f->data, content, n);
    f->data[n] = 0;
    f->size = n;
    return (int)n;
}

int fs_delete(const char *path) {
    file_t *f = find(path);
    if (!f) return -1;
    kfree(f->data);
    memset(f, 0, sizeof(*f));
    return 0;
}

void fs_list(const char *path) {
    (void)path;
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used) {
            console_write(files[i].path);
            console_write(" ");
        }
    }
    console_write("\n");
}
