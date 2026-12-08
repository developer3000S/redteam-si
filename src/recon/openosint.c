#include "openosint.h"
#include "../core/logger.h"
#include "../core/utils.h"
#include <stdlib.h>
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
    if (target == NULL) {
        return -1;
    }

    rt_logger_log(RT_LOG_INFO, "recon", "openosint_run", "Запуск OpenOSINT на target=%s, mode=%d", target, mode);

    // Заглушка реализации
    // TODO: В будущем здесь будет:
    // 1. Создание текущего процесса CLI команды: openosint -t <target> -m <mode>
    // 2. Обработка вывода (JSON + парсинг)
    // 3. Заполнение g_results

    // Создаем заглушку результата
    g_results = calloc(1, sizeof(openosint_result_t));
    if (g_results == NULL) {
        rt_logger_log(RT_LOG_ERROR, "recon", "openosint_run", "Ошибка выделения памяти");
        return -1;
    }

    g_results->target = strdup(target);
    g_results->ip_count = 0;
    g_results->port_count = 0;
    g_results->tech_count = 0;

    rt_logger_log(RT_LOG_INFO, "recon", "openosint_run", "Завершено (заглушка)");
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
