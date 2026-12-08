#ifndef REDTEAM_RECON_OPENOSINT_H
#define REDTEAM_RECON_OPENOSINT_H

#include "redteam.h"
#include <json-c/json.h>

// Режимы разведки
typedef enum recon_mode {
    RECON_MODE_FAST = 1,
    RECON_MODE_FULL
} recon_mode_t;

// Результаты OpenOSINT
typedef struct openosint_result {
    char* target;
    char* domain;
    char* ip_addresses[64];
    int ip_count;
    char* port_scans[128];
    int port_count;
    char* technologies[64];
    int tech_count;
    struct json_object* raw_data;
} openosint_result_t;

// Конфигурация OpenOSINT
typedef struct openosint_config {
    const char* target;
    recon_mode_t mode;
    const char* scope;
    int verbose;
    int parallel_workers;
} openosint_config_t;

// Функции API
int openosint_run(const char* target, recon_mode_t mode, const char* scope, int verbose);
int openosint_is_installed(void);
void openosint_cleanup(void);
openosint_result_t* openosint_get_results(void);

#endif // REDTEAM_RECON_OPENOSINT_H
