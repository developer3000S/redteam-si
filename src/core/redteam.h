#ifndef REDTEAM_REDTEAM_H
#define REDTEAM_REDTEAM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <errno.h>
#include <signal.h>
#include <getopt.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/param.h>
#include <limits.h>
#include <dirent.h>
#include <grp.h>
#include <pwd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

// Версия системы
#define REDTEAM_VERSION "1.0.0"
#define REDTEAM_RELEASE_DATE "2025-12-08"

// Основные пути
#define RT_CONFIG_DIR "~/.redteam"
#define RT_EVIDENCE_DIR "/disk/usb01/.redteam/evidence"
#define RT_LOG_DIR "~/.redteam/logs"
#define RT_TEMP_DIR "/tmp/redteam"
#define RT_CONFIG_FILE "config.yaml"
#define RT_OUT_OF_SCOPE_FILE "out_of_scope.yaml"
#define RT_EGRESS_FILE "egress_allowlist.yaml"

// Максимальные_SIZE
#define RT_MAX_TARGETS 100
#define RT_MAX_TOOLS 300
#define RT_MAX_MODULES 64
#define RT_MAX_EVIDENCE_SIZE (1024 * 1024 * 100) // 100MB
#define RT_MAX_LOG_LINE 4096
#define RT_CVE_CACHE_SIZE 1000

// Разрешения (этика)
typedef enum rt_permission_level {
    RT_PERM_DENIED = 0,
    RT_PERM_ALLOWED = 1,
    RT_PERM_REQUIRES_APPROVAL = 2
} rt_permission_level_t;

// Режимы работы
typedef enum rt_operation_mode {
    RT_MODE_STRICT,
    RT_MODE_LOW_RESOURCE,
    RT_MODE_NORMAL,
    RT_MODE_AGGRESSIVE
} rt_operation_mode_t;

// Статус модуля
typedef enum rt_module_status {
    RT_MODULE_UNUSED = 0,
    RT_MODULE_AVAILABLE = 1,
    RT_MODULE_INSTALLED = 2,
    RT_MODULE_ACTIVE = 3
} rt_module_status_t;

// Структура сессии
typedef struct rt_session {
    char target[256];
    char scope[256];
    char evidence_path[512];
    char config_path[512];
    FILE* log_file;
    rt_permission_level_t permission;
    rt_operation_mode_t mode;
    time_t start_time;
    struct rt_session* next;
} rt_session_t;

// Модуль платформы
typedef struct rt_module {
    const char* name;
    const char* directory;
    rt_module_status_t status;
    void* context;
} rt_module_t;

// Важно: Конфигурация вынесена в config.h
// Важно: Логирование вынесено в logger.h
// Важно: Утилиты вынесены в utils.h

// Функции ядра
extern int rt_init(int argc, char** argv, int verbosity);
extern void rt_cleanup();
extern rt_session_t* rt_session_create(const char* target, const char* scope);
extern void rt_session_destroy(rt_session_t* session);
extern int rt_session_run_command(rt_session_t* session, const char* command, char** args);
extern int rt_session_generate_report(rt_session_t* session, const char* format);

// Управление модулями
extern int rt_module_load(const char* name);
extern int rt_module_unload(const char* name);
extern int rt_module_is_available(const char* name);
extern void rt_module_get_status(const char* name, rt_module_status_t* status);

// Этические проверки
extern int rt_validate_target(const char* target);
extern int rt_validate_scope(const char* target, const char* scope);
extern int rt_verify_permission(const char* target);
extern int rt_check_egress(const char* destination);

// Прикладные символы (используются CLI и модулями)
#define RT_COLOR_RESET "\033[0m"
#define RT_COLOR_RED "\033[0;31m"
#define RT_COLOR_GREEN "\033[0;32m"
#define RT_COLOR_YELLOW "\033[1;33m"
#define RT_COLOR_BLUE "\033[0;34m"
#define RT_COLOR_CYAN "\033[0;36m"
#define RT_COLOR_MAGENTA "\033[0;35m"
#define RT_COLOR_BOLD "\033[1m"

// Маппинг MITRE ATT&CK (заглушка)
typedef struct rt_mitre_technique {
    char* id;
    char* name;
    char* description;
} rt_mitre_technique_t;

#endif // REDTEAM_REDTEAM_H
