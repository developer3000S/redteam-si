#include "logger.h"
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

// Глобальные настройки логирования
static rt_logger_settings_t g_logger_settings = {
    .min_level = RT_LOG_INFO,
    .file_handle = NULL,
    .log_file_path = NULL,
    .use_colors = 1, // По умолчанию включены цвета
    .verbose_mode = 0
};

// Инициализация логгера
void rt_logger_init() {
    g_logger_settings.min_level = RT_LOG_INFO;
    g_logger_settings.use_colors = 1;
    g_logger_settings.verbose_mode = 0;

    // Путь по умолчанию в ~/.redteam/logs
    char log_path[PATH_MAX];
    char home[PATH_MAX];
    struct passwd* pw = getpwuid(getuid());
    if (pw != NULL) {
        snprintf(home, sizeof(home), "%s", pw->pw_dir);
    } else {
        snprintf(home, sizeof(home), "/root");
    }
    snprintf(log_path, sizeof(log_path), "%s/.redteam/logs/redteam.log", home);
    rt_logger_set_file(log_path);
}

// Установка файла логирования
void rt_logger_set_file(const char* path) {
    if (g_logger_settings.log_file_path != NULL) {
        free(g_logger_settings.log_file_path);
    }

    g_logger_settings.log_file_path = strdup(path);
    if (g_logger_settings.log_file_path == NULL) {
        return;
    }

    // Закрываем старый файл (если был открыт)
    if (g_logger_settings.file_handle != NULL) {
        fclose(g_logger_settings.file_handle);
    }

    // Открываем файл для дополнения
    g_logger_settings.file_handle = fopen(path, "a");
    if (g_logger_settings.file_handle == NULL) {
        fprintf(stderr, "Ошибка открытия файла логов: %s\n", path);
    }
}

// Установка уровня логирования
void rt_logger_set_level(rt_log_level_t level) {
    g_logger_settings.min_level = level;
}

// Управление цветами
void rt_logger_set_colors(int use_colors) {
    g_logger_settings.use_colors = use_colors;
}

// Режим подробной отладки
void rt_logger_set_verbose(int verbose) {
    g_logger_settings.verbose_mode = verbose;
    if (verbose) {
        g_logger_settings.min_level = RT_LOG_DEBUG;
    } else {
        g_logger_settings.min_level = RT_LOG_INFO;
    }
}

// Получение строкового представления уровня
static const char* get_log_level_str(rt_log_level_t level) {
    switch (level) {
        case RT_LOG_DEBUG: return "DEBUG";
        case RT_LOG_INFO: return "INFO";
        case RT_LOG_WARN: return "WARN ";
        case RT_LOG_ERROR: return "ERROR";
        default: return "INFO";
    }
}

// Получение цвета для терминала
static const char* get_color_for_level(rt_log_level_t level) {
    switch (level) {
        case RT_LOG_DEBUG: return "\033[90m"; // серый
        case RT_LOG_INFO: return "\033[36m"; // голубой
        case RT_LOG_WARN: return "\033[33m"; // желтый
        case RT_LOG_ERROR: return "\033[31m"; // красный
        default: return "\033[0m";
    }
}

// Функция логирования
void rt_logger_log(int level, const char* module, const char* function, const char* format, ...) {
    // Проверка уровня
    if (level < g_logger_settings.min_level) {
        return;
    }

    // Форматирование
    char message[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(message, sizeof(message), format, args);
    va_end(args);

    // Получение времени
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    char time_str[64];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);

    // Формирование строки логирования
    char log_line[2048];
    if (g_logger_settings.use_colors && level >= RT_LOG_INFO) {
        // Вывод в терминал с цветами
        const char* color = get_color_for_level(level);
        fprintf(stdout, "%s[%s] [%s:%s] %s%s%s\n", color, time_str, module, function, get_log_level_str(level), message, RT_COLOR_RESET);
    } else {
        // Формат для файла логов
        snprintf(log_line, sizeof(log_line), "[%s] [%s:%s] %s: %s\n", time_str, module, function, get_log_level_str(level), message);
        if (g_logger_settings.file_handle != NULL) {
            fprintf(g_logger_settings.file_handle, "%s", log_line);
            fflush(g_logger_settings.file_handle);
        }
        // Также выводить в stderr для CLI
        fprintf(stderr, "%s", log_line);
    }
}

// Логирование с va_list
void rt_logger_logv(int level, const char* module, const char* function, const char* format, va_list args) {
    if (level < g_logger_settings.min_level) {
        return;
    }

    char message[1024];
    vsnprintf(message, sizeof(message), format, args);

    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    char time_str[64];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);

    if (g_logger_settings.use_colors && level >= RT_LOG_INFO) {
        const char* color = get_color_for_level(level);
        fprintf(stdout, "%s[%s] [%s:%s] %s%s%s\n", color, time_str, module, function, get_log_level_str(level), message, RT_COLOR_RESET);
    } else {
        char log_line[2048];
        snprintf(log_line, sizeof(log_line), "[%s] [%s:%s] %s: %s\n", time_str, module, function, get_log_level_str(level), message);
        if (g_logger_settings.file_handle != NULL) {
            fprintf(g_logger_settings.file_handle, "%s", log_line);
            fflush(g_logger_settings.file_handle);
        }
        fprintf(stderr, "%s", log_line);
    }
}

// Логирование доказательств
void rt_logger_evidence(const char* evidence_type, const char* data) {
    if (g_logger_settings.file_handle != NULL) {
        fprintf(g_logger_settings.file_handle, "\n=== ДОКАЗАТЕЛЬСТВО [%s] ===\n", evidence_type);
        fwrite(data, strlen(data), 1, g_logger_settings.file_handle);
        fprintf(g_logger_settings.file_handle, "\n\n");
        fflush(g_logger_settings.file_handle);
    }
}

// Логирование доказательств в JSON
void rt_logger_evidence_json(const char* evidence_type, const char* json_data) {
    if (g_logger_settings.file_handle != NULL) {
        fprintf(g_logger_settings.file_handle, "\n=== ДОКАЗАТЕЛЬСТВО JSON [%s] ===\n", evidence_type);
        fwrite(json_data, strlen(json_data), 1, g_logger_settings.file_handle);
        fprintf(g_logger_settings.file_handle, "\n\n");
        fflush(g_logger_settings.file_handle);
    }
}

// Вывод заголовка
void rt_print_header(const char* title) {
    const char* color = RT_COLOR_CYAN RT_COLOR_BOLD;
    int width = 80;
    fprintf(stdout, "\n");
    fprintf(stdout, "%s", color);
    for (int i = 0; i < width; i++) {
        fprintf(stdout, "=");
    }
    fprintf(stdout, "\n");
    fprintf(stdout, "%s", color);
    fprintf(stdout, "%*s%s%*s\n", (width - (int)strlen(title) - 4)/2, "", title, (width - (int)strlen(title) - 4)/2, "");
    fprintf(stdout, "%s", color);
    for (int i = 0; i < width; i++) {
        fprintf(stdout, "=");
    }
    fprintf(stdout, "\n%s\n\n", RT_COLOR_RESET);
}

// Успешное сообщение
void rt_print_success(const char* message) {
    const char* color = RT_COLOR_GREEN;
    fprintf(stdout, "%s✅ %s%s\n", color, message, RT_COLOR_RESET);
}

// Предупреждение
void rt_print_warning(const char* message) {
    const char* color = RT_COLOR_YELLOW;
    fprintf(stdout, "%s⚠️  %s%s\n", color, message, RT_COLOR_RESET);
}

// Ошибка
void rt_print_error(const char* message) {
    const char* color = RT_COLOR_RED;
    fprintf(stdout, "%s❌ %s%s\n", color, message, RT_COLOR_RESET);
}

// Информационное сообщение
void rt_print_info(const char* message) {
    fprintf(stdout, "%sℹ️   %s\n", RT_COLOR_BLUE, message);
}

// Очистка лога
void rt_logger_clear_log(const char* path) {
    if (path == NULL) return;
    FILE* file = fopen(path, "w");
    if (file != NULL) {
        fclose(file);
    }
}

// Ротация логов
void rt_logger_rotate_logs(const char* base_path, int max_files) {
    // Простая ротация: rename log.1 -> log.2, ..., log.N -> delete, current -> log.1
    char path[PATH_MAX];
    snprintf(path, sizeof(path), "%s/redteam.log", base_path);

    for (int i = max_files - 1; i >= 1; i--) {
        char from[PATH_MAX], to[PATH_MAX];
        snprintf(from, sizeof(from), "%s/redteam.log.%d", base_path, i);
        snprintf(to, sizeof(to), "%s/redteam.log.%d", base_path, i + 1);
        rename(from, to);
    }

    rename(path, "redteam.log.1");
}
