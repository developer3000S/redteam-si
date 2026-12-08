/**
 * @file linux_api.c
 * @brief Linux-specific API for RED TEAM PLATFORM
 */

#include "platform.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linux-specific implementations (if needed)
// Many functions are already in platform.c with POSIX

int get_network_interfaces(char **ifaces, size_t count) {
    // Linux: read /proc/net/dev or use ioctls
    // Simplified: return -1 for now
    return -1;
}

int get_system_load() {
    // Linux: read /proc/loadavg
    FILE *fp = fopen("/proc/loadavg", "r");
    if (!fp) return -1;
    double load;
    fscanf(fp, "%lf", &load);
    fclose(fp);
    return (int)load;
}

int set_cpu_affinity(pid_t pid, int cpu_number) {
    // Linux: use sched_setaffinity
    int result = sched_setaffinity(pid, sizeof(cpu_set_t), &affinity);
    return result;
}
