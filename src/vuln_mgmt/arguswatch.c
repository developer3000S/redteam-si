#include "arguswatch.h"
#include "../core/logger.h"
#include <stdlib.h>
#include <string.h>

// Глобальные данные (заглушка)
static char** g_threats = NULL;
static int g_threat_count = 0;

// Запуск мониторинга (заглушка)
int arguswatch_monitor(const char* target, int real_time) {
    rt_logger_log(RT_LOG_INFO, "vuln_mgmt", "arguswatch_monitor", "target=%s, real_time=%s",
                  target ? target : "не указан", real_time ? "включен" : "выключен");
    return 0;
}

// Получение угроз (заглушка)
int arguswatch_get_threats(const char* target, char** threats, int* count) {
    if (threats == NULL || count == NULL) {
        return -1;
    }
    *count = g_threat_count;
    *threats = NULL; // Заглушка: установить NULL
    return 0;
}
