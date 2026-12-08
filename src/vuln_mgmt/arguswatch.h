#ifndef REDTEAM_VULN_MGMT_ARGUSWATCH_H
#define REDTEAM_VULN_MGMT_ARGUSWATCH_H

#include "redteam.h"

// Конфигурация ArgusWatch
typedef struct arguswatch_config {
    const char* target;
    int real_time;
} arguswatch_config_t;

// Функции API
int arguswatch_monitor(const char* target, int real_time);
int arguswatch_get_threats(const char* target, char** threats, int* count);

#endif // REDTEAM_VULN_MGMT_ARGUSWATCH_H
