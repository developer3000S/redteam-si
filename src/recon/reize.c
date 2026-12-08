#include "reize.h"
#include "../core/logger.h"
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include <json-c/json.h>

// Глобальные данные результатов
static reize_result_t* g_reize_results = NULL;

// Проверка установки (заглушка)
int reize_is_installed(void) {
    return system("command -v reize >/dev/null 2>&1");
}

// Запуск Reize
int reize_run(const char* target, reize_mode_t mode, int verbose) {
    if (target == NULL) {
        rt_logger_log(RT_LOG_ERROR, "recon", "reize_run", "Цель не указана");
        return -1;
    }

    rt_logger_log(RT_LOG_INFO, "recon", "reize_run", "Запуск Reize на target=%s, mode=%s",
                  target, mode == REIZE_MODE_PASSIVE ? "passive" : "active");

    // Проверка установки reize
    if (reize_is_installed() != 0) {
        rt_logger_log(RT_LOG_WARN, "recon", "reize_run", "Reize не установлен, выполнение невозможно");
        return -1;
    }

    char cmd[1024];
    const char* mode_flag = (mode == REIZE_MODE_PASSIVE) ? "--passive" : "--active";
    snprintf(cmd, sizeof(cmd), "reize -t %s %s", target, mode_flag);
    int rc = system(cmd);
    if (rc == -1) {
        rt_logger_log(RT_LOG_ERROR, "recon", "reize_run", "Ошибка запуска процесса: %s", cmd);
        return -1;
    }
    int exit_status = WEXITSTATUS(rc);
    if (exit_status != 0) {
        rt_logger_log(RT_LOG_WARN, "recon", "reize_run", "reize завершился с кодом %d", exit_status);
        return -1;
    }

    // Создаем простую заглушку результата для будущих вызовов
    g_reize_results = calloc(1, sizeof(reize_result_t));
    if (g_reize_results == NULL) {
        rt_logger_log(RT_LOG_ERROR, "recon", "reize_run", "Ошибка выделения памяти после реиза");
        return -1;
    }
    g_reize_results->target = strdup(target);
    g_reize_results->vulnerabilities_found = 1; // упрощенно
    g_reize_results->vulnerability_details = NULL;
    g_reize_results->vuln_count = 0;

    return 0;
}

// Получение результатов
reize_result_t* reize_get_results(void) {
    return g_reize_results;
}

// Очистка ресурсов
void reize_cleanup(void) {
    if (g_reize_results != NULL) {
        if (g_reize_results->target) free(g_reize_results->target);
        if (g_reize_results->raw_data) json_object_put(g_reize_results->raw_data);
        // Освобождение деталей уязвимостей
        if (g_reize_results->vulnerability_details) {
            for (int i = 0; i < g_reize_results->vuln_count; i++) {
                free(g_reize_results->vulnerability_details[i]);
            }
            free(g_reize_results->vulnerability_details);
        }
        free(g_reize_results);
        g_reize_results = NULL;
    }
}
