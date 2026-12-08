#ifndef REDTEAM_VULN_MGMT_VULNPILOT_H
#define REDTEAM_VULN_MGMT_VULNPILOT_H

#include "redteam.h"

// Конфигурация VulnPilot
typedef struct vulnpilot_config {
    const char* target;
    int schedule;
    const char* scanner_profile;
} vulnpilot_config_t;

// Функции API
int vulnpilot_scan(const char* target, const char* profile, int schedule);
int vulnpilot_is_installed(void);

#endif // REDTEAM_VULN_MGMT_VULNPILOT_H
