#include "parser.h"
#include "commands.h"
#include <getopt.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void print_command_help(const rt_cli_command_t* cmd) {
    if (cmd == NULL) return;
    fprintf(stdout, RT_COLOR_CYAN "\nКоманда: %s\n", cmd->name);
    fprintf(stdout, RT_COLOR_BOLD "%s\n\n", cmd->description);
    fprintf(stdout, "Использование:\n  redteam %s [опции]\n\n", cmd->name);
    if (cmd->args != NULL && cmd->arg_count > 0) {
        fprintf(stdout, RT_COLOR_BOLD "Опции:\n" RT_COLOR_RESET);
        for (size_t i = 0; i < cmd->arg_count; i++) {
            const rt_cli_arg_t* arg = &cmd->args[i];
            if (arg->short_name != NULL && arg->long_name != NULL) {
                fprintf(stdout, "  %-3s, %-15s %s\n", arg->short_name, arg->long_name, arg->description);
            }
        }
    }
}

static void print_command_error(const char* message) {
    fprintf(stdout, RT_COLOR_RED "ОШИБКА: %s\n" RT_COLOR_RESET, message);
}

static const rt_cli_command_t commands[] = {
    { "status", "Отображение статуса всех модулей системы", NULL, 0, handle_status },
    { "recon", "Запуск разведки и сбора информации",
        (const rt_cli_arg_t[]){
            { "-t", "--target", ARG_STRING, 0, NULL, "Целевая сеть/хост", NULL, 0 },
            { "-m", "--mode", ARG_CHOICE, 0, "fast", "Режим разведки",
                (const rt_choice_option_t[]){ { "fast","Быстрая разведка" }, { "full","Полная разведка" } }, 2 },
            { "-s", "--scope", ARG_STRING, 0, "*", "Допустимые цели", NULL, 0 }
        }, 3, handle_recon },
    { "attack", "Запуск офенсивных инструментов",
        (const rt_cli_arg_t[]){
            { "-t", "--target", ARG_STRING, 1, NULL, "Целевой хост/сеть", NULL, 0 },
            { "-l", "--tool", ARG_STRING, 0, NULL, "Конкретный инструмент", NULL, 0 },
            { "-v", "--vectors", ARG_STRING, 0, NULL, "Типы векторов атаки", NULL, 0 }
        }, 3, handle_attack },
    { "agent", "Управление автономными ИИ-агентами",
        (const rt_cli_arg_t[]){
            { "-a", "--agent", ARG_STRING, 0, "strix", "Имя агента", NULL, 0 },
            { "-s", "--scope", ARG_STRING, 0, "in", "Границы действия (in/out)", NULL, 0 },
            { "-p", "--priority", ARG_CHOICE, 0, "normal", "Приоритет выполнения",
                (const rt_choice_option_t[]){ { "low","Низкий приоритет" }, { "normal","Нормальный приоритет" }, { "high","Высокий приоритет" } }, 3 }
        }, 3, handle_agent },
    { "vuln", "Управление уязвимостями",
        (const rt_cli_arg_t[]){
            { "-s", "--scanner", ARG_STRING, 0, "vulnpilot", "Сканер уязвимостей", NULL, 0 },
            { "-t", "--target", ARG_STRING, 0, NULL, "Целевая система", NULL, 0 },
            { "", "--schedule", ARG_BOOLEAN, 0, "0", "Запланировать сканирование", NULL, 0 }
        }, 3, handle_vuln },
    { "report", "Генерация отчета",
        (const rt_cli_arg_t[]){
            { "-f", "--format", ARG_CHOICE, 0, "pdf", "Формат отчета",
                (const rt_choice_option_t[]){ { "pdf","PDF отчет" }, { "html","HTML отчет" }, { "json","JSON отчет" }, { "markdown","Markdown отчет" } }, 4 },
            { "", "--mitre", ARG_BOOLEAN, 0, "1", "Включить MITRE ATT&CK", NULL, 0 },
            { "", "--owasp", ARG_BOOLEAN, 0, "1", "Включить OWASP", NULL, 0 }
        }, 3, handle_report },
    { "config", "Управление конфигурацией",
        (const rt_cli_arg_t[]){
            { "", "--reset", ARG_BOOLEAN, 0, "0", "Полный сброс конфигурации", NULL, 0 }
        }, 1, handle_config },
    { "clean", "Очистка временных файлов",
        (const rt_cli_arg_t[]){
            { "", "--temp", ARG_BOOLEAN, 0, "1", "Очистить временные файлы", NULL, 0 },
            { "", "--evidence", ARG_BOOLEAN, 0, "0", "Очистить доказательства", NULL, 0 },
            { "", "--all", ARG_BOOLEAN, 0, "0", "Полная очистка", NULL, 0 }
        }, 3, handle_clean },
    { "pentestswarm", "Запуск Pentest Swarm AI",
        (const rt_cli_arg_t[]){
            { "-t", "--tool", ARG_STRING, 0, "pentestswarm", "Выберите инструмент Armur-Ai", NULL, 0 }
        }, 1, handle_pentestswarm },
    { "trishul", "Запуск Trishul",
        (const rt_cli_arg_t[]){
            { "-t", "--target", ARG_STRING, 1, NULL, "Целевая система", NULL, 0 },
            { "-f", "--format", ARG_CHOICE, 0, "json", "Формат вывода",
                (const rt_choice_option_t[]){ { "json","JSON формат" }, { "sarif","SARIF формат" } }, 2 }
        }, 2, handle_trishul },
    { "hayagriva", "Запуск Hayagriva",
        (const rt_cli_arg_t[]){
            { "-t", "--target", ARG_STRING, 1, NULL, "Целевая система", NULL, 0 },
            { "-m", "--mode", ARG_CHOICE, 0, "passive", "Режим разведки",
                (const rt_choice_option_t[]){ { "passive","Пассивный режим" }, { "active","Активный режим" } }, 2 }
        }, 2, handle_hayagriva },
    { "nilavar", "Запуск Nilavar (менеджер секретов)",
        (const rt_cli_arg_t[]){
            { "-v", "--vault", ARG_STRING, 0, "/disk/usb01/.redteam-nvault.age", "Путь к хранилищу", NULL, 0 },
            { "-a", "--action", ARG_CHOICE, 0, "list", "Действие",
                (const rt_choice_option_t[]){ { "list","Список записей" }, { "add","Добавить запись" }, { "get","Получить запись" }, { "backup","Создать резервную копию" } }, 4 }
        }, 2, handle_nilavar }
};

static const size_t COMMAND_COUNT = sizeof(commands) / sizeof(commands[0]);

int rt_parser_init(rt_cli_context_t* ctx) {
    if (ctx == NULL) return -1;
    memset(ctx, 0, sizeof(rt_cli_context_t));
    ctx->verbose = 0;
    snprintf(ctx->config_path, sizeof(ctx->config_path), "%s/config.yaml", RT_CONFIG_DIR);
    return 0;
}

void rt_parser_cleanup(rt_cli_context_t* ctx) {
    if (ctx == NULL) return;
    ctx->config = NULL;
    memset(ctx, 0, sizeof(rt_cli_context_t));
}

void rt_parser_print_error(const char* message) {
    fprintf(stdout, RT_COLOR_RED "ОШИБКА: %s\n" RT_COLOR_RESET, message);
}

void rt_parser_print_help(const rt_cli_command_t* cmd) {
    print_command_help(cmd);
}

int rt_parser_parse(int argc, char** argv, rt_cli_command_t** cmd, rt_cli_args_t* args) {
    if (argc < 2) {
        print_banner();
        printf("RED TEAM PLATFORM CLI v1.0.0\n");
        printf("Авторизованное тестирование на проникновение\n\n");
        printf("Использование: %s <команда> [опции]\n\n", argv[0]);
        printf("Доступные команды:\n");
        for (size_t i = 0; i < COMMAND_COUNT; i++) {
            printf("  %-12s %s\n", commands[i].name, commands[i].description);
        }
        printf("\nПримеры:\n  redteam status\n  redteam recon --target 192.168.1.0/24 --mode fast\n  redteam attack --target example.com\n");
        return -1;
    }

    const char* subcommand = argv[1];
    *cmd = NULL;
    for (size_t i = 0; i < COMMAND_COUNT; i++) {
        if (strcmp(subcommand, commands[i].name) == 0) {
            *cmd = &commands[i];
            break;
        }
    }

    if (*cmd == NULL) {
        if (strcmp(subcommand, "help") == 0) {
            for (size_t i = 0; i < COMMAND_COUNT; i++) {
                print_command_help(&commands[i]);
                printf("\n");
            }
            return 0;
        }
        print_command_error("Неизвестная команда");
        return -1;
    }

    memset(args, 0, sizeof(rt_cli_args_t));
    for (size_t i = 0; i < (*cmd)->arg_count; i++) {
        const rt_cli_arg_t* arg = &(*cmd)->args[i];
        if (arg->default_value != NULL) {
            // Установка значений по умолчанию
        }
    }

    // Простой парсинг аргументов
    int opt;
    const char* optstring = "t:m:s:l:v:a:p:f:";
    while ((opt = getopt(argc, argv, optstring)) != -1) {
        switch (opt) {
            case 't': // target
                strncpy(args->target, optarg, sizeof(args->target) - 1);
                args->target[sizeof(args->target) - 1] = '\0';
                break;
            case 'm': // mode
                strncpy(args->mode, optarg, sizeof(args->mode) - 1);
                args->mode[sizeof(args->mode) - 1] = '\0';
                break;
            case 's': // scope
                strncpy(args->scope, optarg, sizeof(args->scope) - 1);
                args->scope[sizeof(args->scope) - 1] = '\0';
                break;
            case 'l': // tool (переназначено на режим для совместимости)
                strncpy(args->mode, optarg, sizeof(args->mode) - 1);
                args->mode[sizeof(args->mode) - 1] = '\0';
                break;
            case 'v': // vectors (игнорируется)
                break;
            case 'a': // agent
                strncpy(args->agent, optarg, sizeof(args->agent) - 1);
                args->agent[sizeof(args->agent) - 1] = '\0';
                break;
            case 'p': // priority
                strncpy(args->priority, optarg, sizeof(args->priority) - 1);
                args->priority[sizeof(args->priority) - 1] = '\0';
                break;
            case 'f': // format
                strncpy(args->format, optarg, sizeof(args->format) - 1);
                args->format[sizeof(args->format) - 1] = '\0';
                break;
            case '?': return -1;
            default: break;
        }
    }
    return 0;
}
