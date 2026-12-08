#ifndef REDTEAM_LOGGER_H
#define REDTEAM_LOGGER_H

#include "redteam.h"
#include <stdio.h>
#include <stdarg.h>

// Уровни логирования
typedef enum rt_log_level {
    RT_LOG_DEBUG = 0,
    RT_LOG_INFO = 1,
    RT_LOG_WARN = 2,
    RT_LOG_ERROR = 3
} rt_log_level_t;

// Глобальные настройки логирования
typedef struct rt_logger_settings {
    rt_log_level_t min_level;
    FILE* file_handle;
    char* log_file_path;
    int use_colors;
    int verbose_mode;
} rt_logger_settings_t;

// Инициализация и настройка
extern void rt_logger_init();
extern void rt_logger_set_file(const char* path);
extern void rt_logger_set_level(rt_log_level_t level);
extern void rt_logger_set_colors(int use_colors);
extern void rt_logger_set_verbose(int verbose);

// Основные функции логирования
extern void rt_logger_log(int level, const char* module, const char* function, const char* format, ...);
extern void rt_logger_logv(int level, const char* module, const char* function, const char* format, va_list args);

// Простые макросы для удобного использования
#define RT_LOG_DEBUG(module, format, ...) \
    rt_logger_log(RT_LOG_DEBUG, module, __func__, format, ##__VA_ARGS__)

#define RT_LOG_INFO(module, format, ...) \
    rt_logger_log(RT_LOG_INFO, module, __func__, format, ##__VA_ARGS__)

#define RT_LOG_WARN(module, format, ...) \
    rt_logger_log(RT_LOG_WARN, module, __func__, format, ##__VA_ARGS__)

#define RT_LOG_ERROR(module, format, ...) \
    rt_logger_log(RT_LOG_ERROR, module, __func__, format, ##__VA_ARGS__)

// Логирование доказательств (для compliance)
extern void rt_logger_evidence(const char* evidence_type, const char* data);
extern void rt_logger_evidence_json(const char* evidence_type, const char* json_data);

// Вывод в терминал
extern void rt_print_header(const char* title);
extern void rt_print_success(const char* message);
extern void rt_print_warning(const char* message);
extern void rt_print_error(const char* message);
extern void rt_print_info(const char* message);

// Утилиты логгеров
extern void rt_logger_clear_log(const char* path);
extern void rt_logger_rotate_logs(const char* base_path, int max_files);

#endif // REDTEAM_LOGGER_H
