#include "openosint.h"
#include "../core/logger.h"
#include "../core/utils.h"
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

// Глобальные данные результатов
static openosint_result_t* g_results = NULL;

// Проверка, установлен ли OpenOSINT (заглушка)
int openosint_is_installed(void) {
    // Проверяем наличие исполняемого файла (например, "openosint" в PATH)
    return system("command -v openosint >/dev/null 2>&1");
}

// Основной запуск OpenOSINT
int openosint_run(const char* target, recon_mode_t mode, const char* scope, int verbose) {
    (void)mode; (void)verbose; // suppress unused warnings
    if (target == NULL) {
        rt_logger_log(RT_LOG_ERROR, "recon", "openosint_run", "Цель не указана");
        return -1;
    }

    rt_logger_log(RT_LOG_INFO, "recon", "openosint_run", "Запуск OpenOSINT для target=%s, scope=%s",
                  target, scope ? scope : "*");

    char cmd[1024];
    // Используем nmap для проверки активности (ping scan)
    snprintf(cmd, sizeof(cmd), "nmap -sn %s", target);
    int rc = system(cmd);
    if (rc == -1) {
        rt_logger_log(RT_LOG_ERROR, "recon", "openosint_run", "Ошибка выполнения: %s", cmd);
        return -1;
    }
    int exit_status = WEXITSTATUS(rc);
    if (exit_status != 0) {
        rt_logger_log(RT_LOG_WARN, "recon", "openosint_run", "nmap завершился с кодом %d", exit_status);
        return -1;
    }
    return 0;
}

// Получение результатов
openosint_result_t* openosint_get_results(void) {
    return g_results;
}

// Очистка ресурсов
void openosint_cleanup(void) {
    if (g_results != NULL) {
        if (g_results->target) free(g_results->target);
        if (g_results->raw_data) json_object_put(g_results->raw_data);
        free(g_results);
        g_results = NULL;
    }
}
