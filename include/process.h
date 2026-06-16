#ifndef AOS_PROCESS_H
#define AOS_PROCESS_H

#include "types.h"

typedef enum {
    PROC_UNUSED = 0,
    PROC_READY,
    PROC_RUNNING,
    PROC_BLOCKED,
    PROC_ZOMBIE
} proc_state_t;

typedef struct proc {
    int pid;
    int ppid;
    proc_state_t state;
    int exit_code;
    int time_slice;
    char name[32];
    void (*entry)(void);
    struct proc *next;
} proc_t;

void process_init(void);
proc_t *process_create(const char *name, void (*entry)(void), int ppid);
void process_run(void);
void process_yield(void);
void process_exit(int code);
proc_t *process_current(void);
void process_list(void);
int process_kill(int pid);

#endif
