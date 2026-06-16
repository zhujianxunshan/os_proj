#include "process.h"
#include "console.h"
#include "util.h"

#define MAX_PROC 32

static proc_t procs[MAX_PROC];
static int next_pid = 1;
static int current = -1;
static int algorithm_rr = 1;

static const char *state_name(proc_state_t s) {
    switch (s) {
    case PROC_READY: return "ready";
    case PROC_RUNNING: return "run";
    case PROC_BLOCKED: return "block";
    case PROC_ZOMBIE: return "zombie";
    default: return "unused";
    }
}

void process_init(void) {
    memset(procs, 0, sizeof(procs));
    current = -1;
}

proc_t *process_create(const char *name, void (*entry)(void), int ppid) {
    for (int i = 0; i < MAX_PROC; i++) {
        if (procs[i].state == PROC_UNUSED) {
            procs[i].pid = next_pid++;
            procs[i].ppid = ppid;
            procs[i].state = PROC_READY;
            procs[i].exit_code = 0;
            procs[i].time_slice = 10;
            procs[i].entry = entry;
            strncpy(procs[i].name, name, sizeof(procs[i].name) - 1);
            return &procs[i];
        }
    }
    return NULL;
}

proc_t *process_current(void) {
    if (current < 0) return NULL;
    return &procs[current];
}

void process_yield(void) {
    if (!algorithm_rr) return;
}

void process_exit(int code) {
    if (current >= 0) {
        procs[current].state = PROC_ZOMBIE;
        procs[current].exit_code = code;
    }
}

int process_kill(int pid) {
    for (int i = 0; i < MAX_PROC; i++) {
        if (procs[i].state != PROC_UNUSED && procs[i].pid == pid) {
            procs[i].state = PROC_ZOMBIE;
            procs[i].exit_code = -1;
            return 0;
        }
    }
    return -1;
}

void process_run(void) {
    for (int round = 0; round < MAX_PROC; round++) {
        for (int i = 0; i < MAX_PROC; i++) {
            if (procs[i].state == PROC_READY) {
                current = i;
                procs[i].state = PROC_RUNNING;
                console_write("sched: pid=");
                console_write_dec(procs[i].pid);
                console_write(" name=");
                console_write(procs[i].name);
                console_write("\n");
                if (procs[i].entry) procs[i].entry();
                if (procs[i].state == PROC_RUNNING) procs[i].state = PROC_ZOMBIE;
            }
        }
    }
}

void process_list(void) {
    console_write("PID PPID STATE   NAME\n");
    for (int i = 0; i < MAX_PROC; i++) {
        if (procs[i].state != PROC_UNUSED) {
            console_write_dec(procs[i].pid);
            console_write("   ");
            console_write_dec(procs[i].ppid);
            console_write("    ");
            console_write(state_name(procs[i].state));
            console_write("   ");
            console_write(procs[i].name);
            console_write("\n");
        }
    }
}
