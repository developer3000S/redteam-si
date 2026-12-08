#ifndef REDTEAM_RECON_REIZE_H
#define REDTEAM_RECON_REIZE_H

#include "redteam.h"

// Режимы Reize
typedef enum reize_mode {
    REIZE_MODE_PASSIVE = 0,
    REIZE_MODE_ACTIVE = 1
} reize_mode_t;

// Конфигурация Reize
typedef struct reize_config {
    const char* target;
    reize_mode_t mode;
    int verbose;
    int use_submodules; // Включать подмодули
} reize_config_t;

// Результаты Reize
typedef struct reize_result {
    char* target;
    int vulnerabilities_found;
    char** vulnerability_details;
    int vuln_count;
    struct json_object* raw_data;
} reize_result_t;

// Функции API
int reize_run(const char* target, reize_mode_t mode, int verbose);
int reize_is_installed(void);
void reize_cleanup(void);
reize_result_t* reize_get_results(void);

#endif // REDTEAM_RECON_REIZE_H
