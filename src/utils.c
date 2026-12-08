/**
 * @file utils.c
 * @brief General utility functions implementation for RED TEAM PLATFORM
 */

#include "utils.h"
#include "platform.h"
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

// Global log level
LogLevel g_log_level = LOG_INFO;

void init_logging(LogLevel level) {
    g_log_level = level;
}

void set_log_level(LogLevel level) {
    g_log_level = level;
}

void log_message(LogLevel level, const char *format, ...) {
    if (level < g_log_level) return;

    time_t now = time(NULL);
    struct tm *time_info = localtime(&now);
    char time_buffer[32];
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", time_info);

    // Check if output is a TTY for color
    int is_tty = isatty(fileno(stdout));

    const char *color = "";
    const char *level_str = "";

    switch (level) {
        case LOG_DEBUG:
            level_str = "[DEBUG]";
            color = COLOR_BLUE;
            break;
        case LOG_INFO:
            level_str = "[INFO]";
            color = COLOR_GREEN;
            break;
        case LOG_WARN:
            level_str = "[WARN]";
            color = COLOR_YELLOW;
            break;
        case LOG_ERROR:
        case LOG_FATAL:
            level_str = "[ERROR]";
            color = COLOR_RED;
            break;
        default:
            level_str = "[???]";
            color = "";
    }

    if (is_tty && level >= LOG_INFO) {
        printf("%s%s %s", color, level_str, COLOR_NC);
    } else {
        printf("%s", level_str);
    }

    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);

    printf("\n");

    if (level == LOG_ERROR || level == LOG_FATAL) {
        fflush(stdout);
    }
}

void generate_uuid(char uuid_out[static 37]) {
    // Simple UUID v4 generation (48 bits random + 16 bits deterministic)
    // This is NOT cryptographically secure; use proper lib for security
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        initialized = 1;
    }

    unsigned long long part1 = (unsigned long long)rand() * RAND_MAX + rand();
    unsigned long long part2 = (unsigned long long)rand() * RAND_MAX + rand();
    unsigned long long part3 = (unsigned long long)rand() * RAND_MAX + rand();
    unsigned long long part4 = (unsigned long long)rand() * RAND_MAX + rand();

    // Format UUID: xxxxxxxx-xxxx-4xxx-8xxx-xxxxxxxxxxxx
    snprintf(uuid_out, 37, "%016llX-%04llX-%04X-%04X-%012llX",
             part1,
             part2 & 0xFFFF,
             (part3 & 0x0FFF) | 0x4000,
             (part4 & 0x3FFF) | 0x8000,
             part4 >> 16);
}

void get_timestamp(char *buffer, size_t size, const char *format) {
    time_t now = time(NULL);
    struct tm *time_info = localtime(&now);
    strftime(buffer, size, format, time_info);
}

void *safe_malloc(size_t size, const char *func_name) {
    void *ptr = malloc(size);
    if (!ptr) {
        LOG_ERROR("malloc failed in %s", func_name);
        return NULL;
    }
    return ptr;
}

char *safe_strdup(const char *str) {
    if (!str) return NULL;
    char *dup = malloc(strlen(str) + 1);
    if (!dup) {
        LOG_ERROR("strdup failed");
        return NULL;
    }
    strcpy(dup, str);
    return dup;
}

char *string_append(char *buffer, size_t size, const char *str) {
    if (!buffer || !str || size == 0) return buffer;
    size_t current_len = strlen(buffer);
    size_t remaining = size - current_len - 1;
    if (remaining == 0 || strlen(str) > remaining) {
        LOG_ERROR("Buffer overflow in string_append");
        return buffer;
    }
    strcat(buffer, str);
    return buffer;
}

int terminal_supports_color() {
    const char *term = getenv("TERM");
    if (!term) return 0;
    if (strcmp(term, "dumb") == 0) return 0;
    return 1;
}

void print_colored(const char *text, const char *color) {
    int supports_color = terminal_supports_color();
    if (supports_color && color) {
        printf("%s", color);
    }
    printf("%s", text);
    if (supports_color && color) {
        printf("%s", COLOR_NC);
    }
    fflush(stdout);
}

void print_banner(const char *version) {
    char banner[] = COLOR_CYAN "\n"
        "===============================================================================\n"
        "  🛡️  RED TEAM PLATFORM  -  Единый терминал для Автономного Пентестинга\n"
        "===============================================================================\n"
        "  Версия: %s | Платформа: Linux/macOS/Windows\n"
        "  Язык: Русский | Режим: Архитектура C11\n"
        "\n"
        "  Команды:\n"
        "    status      - Статус системы и всех модулей\n"
        "    recon       - Запуск разведки и сбора информации\n"
        "    attack      - Запуск офенсивных инструментов\n"
        "    agents      - Управление автономными ИИ-агентами\n"
        "    vuln        - Управление уязвимостями\n"
        "    report      - Генерация отчетов\n"
        "    config      - Управление конфигурацией\n"
        "    clean       - Очистка временных файлов\n"
        "    help        - Показать эту справку\n"
        "\n"
        "  Примеры:\n"
        "    redteam status\n"
        "    redteam recon --target 192.168.1.0/24 --mode fast\n"
        "    redteam agent run strix --scope in\n"
        "    redteam report generate --format pdf --include-mitre\n"
        "===============================================================================\n" COLOR_NC;
    
    printf(banner, version);
}

int parse_int_array(const char *str, int **arr, size_t *count) {
    size_t capacity = 16;
    *arr = safe_malloc(capacity * sizeof(int));
    if (!*arr) return -1;
    *count = 0;

    char *copy = safe_strdup(str);
    if (!copy) return -1;

    char *token = strtok(copy, ",");
    while (token) {
        int value = atoi(token);
        if (*count >= capacity) {
            capacity *= 2;
            int *new_arr = safe_realloc(*arr, capacity * sizeof(int));
            if (!new_arr) {
                free(copy);
                free(*arr);
                return -1;
            }
            *arr = new_arr;
        }
        (*arr)[(*count)++] = value;
        token = strtok(NULL, ",");
    }

    free(copy);
    return 0;
}

char *trim_string(char *str) {
    if (!str) return NULL;
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    return str;
}

void normalize_path(char *path, size_t size) {
    // Convert to cross-platform format
    // On Windows, convert backslashes to forward slashes
    // On Unix, already using forward slashes
    for (size_t i = 0; i < size - 1; i++) {
        if (path[i] == '\\') {
            path[i] = '/';
        }
    }
}
