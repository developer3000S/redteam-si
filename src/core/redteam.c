#include "redteam.h"
#include "config.h"
#include "logger.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>

// Глобальные структуры
static rt_session_t* active_sessions = NULL;
static rt_config_t* global_config = NULL;
static char* evidence_root = NULL;

// Инициализация системы
int rt_init(int argc, char** argv, int verbosity) {
    // Установка уровня логирования
    rt_logger_set_level(verbosity);

    // Инициализация путей
    char home[PATH_MAX];
    if (getpwuid(getuid()) != NULL) {
        snprintf(home, sizeof(home), "%s", getpwuid(getuid())->pw_dir);
    } else {
        snprintf(home, sizeof(home), "/root");
    }

    // Ссылочный путь конфигурации
    char config_path[PATH_MAX];
    snprintf(config_path, sizeof(config_path), "%s/.redteam/%s", home, RT_CONFIG_FILE);

    // Загрузка конфигурации
    global_config = config_load(config_path);
    if (global_config == NULL) {
        fprintf(stdout, RT_COLOR_YELLOW "ПРЕДУПРЕЖДЕНИЕ: Конфигурация не найдена, используются значения по умолчанию.\n" RT_COLOR_RESET);
        global_config = config_default_create();
    }

    // Инициализация пути доказательств
    snprintf(evidence_root, PATH_MAX, "%s/%s", home, RT_EVIDENCE_DIR);

    // Создание директорий
    mkdir(home, 0755);
    mkdir(config_path, 0755); // Родительская директория
    mkdir(evidence_root, 0755);
    mkdir(home, 0755); // logs
    mkdir(home, 0755); // temp

    // Логирование инициализации
    rt_logger_log(RT_LOG_INFO, "core", "rt_init", "Система инициализирована. Режим: %s", 
                  global_config->profiles.arm_mini_resource_usage ? "LOW" : "NORMAL");

    return 0;
}

// Очистка системы
void rt_cleanup() {
    if (active_sessions != NULL) {
        rt_session_t* current = active_sessions;
        while (current != NULL) {
            rt_session_t* next = current->next;
            free(current);
            current = next;
        }
        active_sessions = NULL;
    }

    if (global_config != NULL) {
        config_destroy(global_config);
        global_config = NULL;
    }

    rt_logger_log(RT_LOG_INFO, "core", "rt_cleanup", "Система очищена");
}

// Создание сессии
rt_session_t* rt_session_create(const char* target, const char* scope) {
    if (target == NULL || strlen(target) == 0) {
        fprintf(stdout, RT_COLOR_RED "ОШИБКА: Target является обязательным параметром.\n" RT_COLOR_RESET);
        return NULL;
    }

    // Проверка этики
    if (rt_validate_target(target) != 0) {
        return NULL;
    }

    // Выделение памяти
    rt_session_t* session = calloc(1, sizeof(rt_session_t));
    if (session == NULL) {
        return NULL;
    }

    // Копирование параметров
    strncpy(session->target, target, sizeof(session->target) - 1);
    strncpy(session->scope, scope ? scope : "*", sizeof(session->scope) - 1);

    // Создание пути доказательств
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    char time_str[64];
    strftime(time_str, sizeof(time_str), "%Y%m%d_%H%M%S", tm_info);

    snprintf(session->evidence_path, sizeof(session->evidence_path),
             "%s/%s_%s_%s", evidence_root, session->target, session->scope, time_str);

    mkdir(session->evidence_path, 0755);

    // Открытие лог-файла
    char log_path[PATH_MAX];
    snprintf(log_path, sizeof(log_path), "%s/logs.txt", session->evidence_path);
    session->log_file = fopen(log_path, "w");
    if (session->log_file == NULL) {
        fprintf(stdout, RT_COLOR_RED "ОШИБКА: Не удалось создать лог-файл %s\n" RT_COLOR_RESET, log_path);
        free(session);
        return NULL;
    }

    // Запись начальной информации
    fprintf(session->log_file, "================================================================================\n");
    fprintf(session->log_file, "RED TEAM PLATFORM SESSION\n");
    fprintf(session->log_file, "Target: %s\n", target);
    fprintf(session->log_file, "Scope: %s\n", session->scope);
    fprintf(session->log_file, "Start Time: %s\n",ctime(&now));
    fprintf(session->log_file, "Evidence Path: %s\n", session->evidence_path);
    fprintf(session->log_file, "================================================================================\n\n");

    session->start_time = now;
    session->permission = global_config->egress_control.egress_guard_mode;

    // Добавление в список активных сессий
    session->next = active_sessions;
    active_sessions = session;

    rt_logger_log(RT_LOG_INFO, "core", "rt_session_create", "Сессия создана. Target: %s, Scope: %s", target, session->scope);

    return session;
}

// Уничтожение сессии
void rt_session_destroy(rt_session_t* session) {
    if (session == NULL) {
        return;
    }

    // Закрытие лог-файла
    if (session->log_file != NULL) {
        fclose(session->log_file);
        session->log_file = NULL;
    }

    // Удаление из списка
    if (active_sessions == session) {
        active_sessions = session->next;
    } else {
        rt_session_t* current = active_sessions;
        while (current != NULL && current->next != session) {
            current = current->next;
        }
        if (current != NULL) {
            current->next = session->next;
        }
    }

    // Свободная память
    free(session);

    rt_logger_log(RT_LOG_INFO, "core", "rt_session_destroy", "Сессия уничтожена");
}

// Запуск команды в сессии
int rt_session_run_command(rt_session_t* session, const char* command, char** args) {
    if (session == NULL || command == NULL) {
        return -1;
    }

    rt_logger_log(RT_LOG_DEBUG, "core", "rt_session_run_command", "Запуск команды: %s", command);

    // Проверка egress
    // TODO: Нужно извлечь target из аргументов для проверки
    // if (rt_check_egress(target) != 0) {
    //     fprintf(stdout, RT_COLOR_RED "ОШИБКА: Недопустимое целевое действие.\n" RT_COLOR_RESET);
    //     return -1;
    // }

    // Запись в лог сессии
    if (session->log_file != NULL) {
        fprintf(session->log_file, "\n--- ЗАПУСК КОМАНДЫ ---\n");
        fprintf(session->log_file, "Command: %s\n", command);
        for (int i = 0; args[i] != NULL; i++) {
            fprintf(session->log_file, "Arg %d: %s\n", i, args[i]);
        }
        fprintf(session->log_file, "\n--- ЗАПИСЬ ВЫВОДА ---\n");
    }

    // Запуск команды через fork/exec
    pid_t pid = fork();

    if (pid == 0) {
        //_CHILD_PROCESS_

        // Логирование в child (stderr)
        fprintf(stderr, "Запуск: %s", command);
        if (args != NULL) {
            for (int i = 0; args[i] != NULL; i++) {
                fprintf(stderr, " %s", args[i]);
            }
            fprintf(stderr, "\n");
        }

        // Выполнение команды
        execvp(command, args);

        // Если exec вернется - ошибка
        perror("execvp failed");
        _exit(127);
    } else if (pid > 0) {
        // _PARENT_PROCESS_

        // Ожидание завершения дочернего процесса
        int status = 0;
        waitpid(pid, &status, 0);

        // Запись результата в лог
        if (session->log_file != NULL) {
            fprintf(session->log_file, "Exit code: %d\n", WEXITSTATUS(status));
        }

        // Логирование
        rt_logger_log(RT_LOG_INFO, "core", "rt_session_run_command", "Команда завершена. Exit code: %d", WEXITSTATUS(status));

        return WEXITSTATUS(status);
    } else {
        // Ошибка fork
        perror("fork failed");
        rt_logger_log(RT_LOG_ERROR, "core", "rt_session_run_command", "Ошибка fork: %s", strerror(errno));
        return -1;
    }
}

// Генерация отчета сессии
int rt_session_generate_report(rt_session_t* session, const char* format) {
    if (session == NULL || format == NULL) {
        return -1;
    }

    // TODO: Реализовать генерацию отчета
    // Поддержка форматов: json, html, markdown, pdf
    rt_logger_log(RT_LOG_INFO, "core", "rt_session_generate_report", "Генерация отчета формата: %s", format);

    return 0;
}

// Загрузка модуля
int rt_module_load(const char* name) {
    if (name == NULL) {
        return -1;
    }

    rt_logger_log(RT_LOG_INFO, "core", "rt_module_load", "Загрузка модуля: %s", name);

    // TODO: Реализовать систему модулей
    // В будущем: динамическая загрузка .so файлов
    return 0;
}

// Разгрузка модуля
int rt_module_unload(const char* name) {
    if (name == NULL) {
        return -1;
    }

    rt_logger_log(RT_LOG_INFO, "core", "rt_module_unload", "Выгрузка модуля: %s", name);
    return 0;
}

// Проверка доступности модуля
int rt_module_is_available(const char* name) {
    if (name == NULL) {
        return 0;
    }
    return 1; // Всегда доступен
}

// Статус модуля
void rt_module_get_status(const char* name, rt_module_status_t* status) {
    if (status != NULL) {
        *status = RT_MODULE_AVAILABLE;
    }
}

// Валидация цели (черный список)
int rt_validate_target(const char* target) {
    if (target == NULL) {
        return -1;
    }

    // Проверка против out_of_scope.yaml
    // TODO: Использовать config.out_of_scope

    // Базовые проверки (например, необходимость Root)
    if (strstr(target, "127.0.0.1") != NULL || strstr(target, "localhost") != NULL) {
        rt_logger_log(RT_LOG_WARN, "core", "rt_validate_target", "Запрещенная цель: localhost");
        fprintf(stdout, RT_COLOR_YELLOW "ВНИМАНИЕ: Атака localhost запрещена.\n" RT_COLOR_RESET);
        return -1;
    }

    return 0;
}

// Валидация области действия
int rt_validate_scope(const char* target, const char* scope) {
    if (target == NULL || scope == NULL) {
        return -1;
    }
    // TODO: Реализовать проверку scope
    return 0;
}

// Проверка разрешения
int rt_verify_permission(const char* target) {
    // TODO: Объединить с config.out_of_scope
    return global_config->egress_control.egress_guard_mode;
}

// Проверка egress
int rt_check_egress(const char* destination) {
    if (destination == NULL) {
        return -1;
    }

    // TODO: Использовать config.egress_allowlist
    // Проверка DNS whitelist и запрещенных портов
    return 0;
}

// Утилиты ядра
int rt_is_valid_ip(const char* ip) {
    struct sockaddr_in sa;
    return inet_pton(AF_INET, ip, &(sa.sin_addr)) > 0;
}

// Очистка доказательств
int rt_cleanup_evidence(const char* evidence_path, int days_old) {
    // TODO: Реализовать очистку старых доказательств
    return 0;
}
