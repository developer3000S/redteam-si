#include "parser.h"
#include "commands.h"
#include <getopt.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Вспомогательная функция для печати помощи по команде
static void print_command_help(const rt_cli_command_t* cmd) {
    if (cmd == NULL) return;
    fprintf(stdout, RT_COLOR_CYAN "\nКоманда: %s\n", cmd->name);
    fprintf(stdout, RT_COLOR_BOLD "%s\n\n", cmd->description);
    fprintf(stdout, "Использование:\n");
    fprintf(stdout, "  redteam %s [опции]\n\n", cmd->name);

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

// Объявление функций-обработчиков (определяются в commands.c)
extern void handle_status(const rt_cli_args_t* args);
extern void handle_recon(const rt_cli_args_t* args);
extern void handle_attack(const rt_cli_args_t* args);
extern void handle_agent(const rt_cli_args_t* args);
extern void handle_vuln(const rt_cli_args_t* args);
extern void handle_report(const rt_cli_args_t* args);
extern void handle_config(const rt_cli_args_t* args);
extern void handle_clean(const rt_cli_args_t* args);
extern void handle_pentestswarm(const rt_cli_args_t* args);
extern void handle_trishul(const rt_cli_args_t* args);
extern void handle_hayagriva(const rt_cli_args_t* args);
extern void handle_nilavar(const rt_cli_args_t* args);

// Определение команд
static const rt_cli_command_t commands[] = {
    {
        .name = "status",
        .description = "Отображение статуса всех модулей системы",
        .args = NULL,
        .arg_count = 0,
        .handler = handle_status
    },
    {
        .name = "recon",
        .description = "Запуск разведки и сбора информации",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "-t", .long_name = "--target", .type = ARG_STRING, .required = 0, .default_value = NULL, .description = "Целевая сеть/хост" },
            { .short_name = "-m", .long_name = "--mode", .type = ARG_CHOICE, .required = 0, .default_value = "fast", .extra.choices = (const rt_choice_option_t[]){
                { .value = "fast", .description = "Быстрая разведка" },
                { .value = "full", .description = "Полная разведка" }
            }, .option_count = 2, .description = "Режим разведки" },
            { .short_name = "-s", .long_name = "--scope", .type = ARG_STRING, .required = 0, .default_value = "*", .description = "Допустимые цели" }
        },
        .arg_count = 3,
        .handler = handle_recon
    },
    {
        .name = "attack",
        .description = "Запуск офенсивных инструментов",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "-t", .long_name = "--target", .type = ARG_STRING, .required = 1, .default_value = NULL, .description = "Целевой хост/сеть" },
            { .short_name = "-l", .long_name = "--tool", .type = ARG_STRING, .required = 0, .default_value = NULL, .description = "Конкретный инструмент" },
            { .short_name = "-v", .long_name = "--vectors", .type = ARG_STRING, .required = 0, .default_value = NULL, .description = "Типы векторов атаки" }
        },
        .arg_count = 3,
        .handler = handle_attack
    },
    {
        .name = "agent",
        .description = "Управление автономными ИИ-агентами",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "-a", .long_name = "--agent", .type = ARG_STRING, .required = 0, .default_value = "strix", .description = "Имя агента" },
            { .short_name = "-s", .long_name = "--scope", .type = ARG_STRING, .required = 0, .default_value = "in", .description = "Границы действия (in/out)" },
            { .short_name = "-p", .long_name = "--priority", .type = ARG_CHOICE, .required = 0, .default_value = "normal", .extra.choices = (const rt_choice_option_t[]){
                { .value = "low", .description = "Низкий приоритет" },
                { .value = "normal", .description = "Нормальный приоритет" },
                { .value = "high", .description = "Высокий приоритет" }
            }, .option_count = 3, .description = "Приоритет выполнения" }
        },
        .arg_count = 3,
        .handler = handle_agent
    },
    {
        .name = "vuln",
        .description = "Управление уязвимостями",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "-s", .long_name = "--scanner", .type = ARG_STRING, .required = 0, .default_value = "vulnpilot", .description = "Сканер уязвимостей" },
            { .short_name = "-t", .long_name = "--target", .type = ARG_STRING, .required = 0, .default_value = NULL, .description = "Целевая система" },
            { .short_name = "", .long_name = "--schedule", .type = ARG_BOOLEAN, .required = 0, .default_value = "0", .description = "Запланировать сканирование" }
        },
        .arg_count = 3,
        .handler = handle_vuln
    },
    {
        .name = "report",
        .description = "Генерация отчета",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "-f", .long_name = "--format", .type = ARG_CHOICE, .required = 0, .default_value = "pdf", .extra.choices = (const rt_choice_option_t[]){
                { .value = "pdf", .description = "PDF отчет" },
                { .value = "html", .description = "HTML отчет" },
                { .value = "json", .description = "JSON отчет" },
                { .value = "markdown", .description = "Markdown отчет" }
            }, .option_count = 4, .description = "Формат отчета" },
            { .short_name = "", .long_name = "--mitre", .type = ARG_BOOLEAN, .required = 0, .default_value = "1", .description = "Включить MITRE ATT&CK" },
            { .short_name = "", .long_name = "--owasp", .type = ARG_BOOLEAN, .required = 0, .default_value = "1", .description = "Включить OWASP" }
        },
        .arg_count = 3,
        .handler = handle_report
    },
    {
        .name = "config",
        .description = "Управление конфигурацией",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "", .long_name = "--reset", .type = ARG_BOOLEAN, .required = 0, .default_value = "0", .description = "Полный сброс конфигурации" }
        },
        .arg_count = 1,
        .handler = handle_config
    },
    {
        .name = "clean",
        .description = "Очистка временных файлов",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "", .long_name = "--temp", .type = ARG_BOOLEAN, .required = 0, .default_value = "1", .description = "Очистить временные файлы" },
            { .short_name = "", .long_name = "--evidence", .type = ARG_BOOLEAN, .required = 0, .default_value = "0", .description = "Очистить доказательства" },
            { .short_name = "", .long_name = "--all", .type = ARG_BOOLEAN, .required = 0, .default_value = "0", .description = "Полная очистка" }
        },
        .arg_count = 3,
        .handler = handle_clean
    },
    {
        .name = "pentestswarm",
        .description = "Запуск Pentest Swarm AI",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "-t", .long_name = "--tool", .type = ARG_STRING, .required = 0, .default_value = "pentestswarm", .description = "Выберите инструмент Armur-Ai" }
        },
        .arg_count = 1,
        .handler = handle_pentestswarm
    },
    {
        .name = "trishul",
        .description = "Запуск Trishul",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "-t", .long_name = "--target", .type = ARG_STRING, .required = 1, .default_value = NULL, .description = "Целевая система" },
            { .short_name = "-f", .long_name = "--format", .type = ARG_CHOICE, .required = 0, .default_value = "json", .extra.choices = (const rt_choice_option_t[]){
                { .value = "json", .description = "JSON формат" },
                { .value = "sarif", .description = "SARIF формат" }
            }, .option_count = 2, .description = "Формат вывода" }
        },
        .arg_count = 2,
        .handler = handle_trishul
    },
    {
        .name = "hayagriva",
        .description = "Запуск Hayagriva",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "-t", .long_name = "--target", .type = ARG_STRING, .required = 1, .default_value = NULL, .description = "Целевая система" },
            { .short_name = "-m", .long_name = "--mode", .type = ARG_CHOICE, .required = 0, .default_value = "passive", .extra.choices = (const rt_choice_option_t[]){
                { .value = "passive", .description = "Пассивный режим" },
                { .value = "active", .description = "Активный режим" }
            }, .option_count = 2, .description = "Режим разведки" }
        },
        .arg_count = 2,
        .handler = handle_hayagriva
    },
    {
        .name = "nilavar",
        .description = "Запуск Nilavar (менеджер секретов)",
        .args = (const rt_cli_arg_t[]){
            { .short_name = "-v", .long_name = "--vault", .type = ARG_STRING, .required = 0, .default_value = "/disk/usb01/.redteam-nvault.age", .description = "Путь к хранилищу" },
            { .short_name = "-a", .long_name = "--action", .type = ARG_CHOICE, .required = 0, .default_value = "list", .extra.choices = (const rt_choice_option_t[]){
                { .value = "list", .description = "Список записей" },
                { .value = "add", .description = "Добавить запись" },
                { .value = "get", .description = "Получить запись" },
                { .value = "backup", .description = "Создать резервную копию" }
            }, .option_count = 4, .description = "Действие" }
        },
        .arg_count = 2,
        .handler = handle_nilavar
    }
};

static const size_t COMMAND_COUNT = sizeof(commands) / sizeof(commands[0]);

// Инициализация парсера
int rt_parser_init(rt_cli_context_t* ctx) {
    if (ctx == NULL) return -1;
    memset(ctx, 0, sizeof(rt_cli_context_t));
    ctx->verbose = 0;
    snprintf(ctx->config_path, sizeof(ctx->config_path), "%s/config.yaml", RT_CONFIG_DIR);
    return 0;
}

// Очистка парсера
void rt_parser_cleanup(rt_cli_context_t* ctx) {
    if (ctx == NULL) return;
    // Очистка config jeśli он загружен
    ctx->config = NULL;
    memset(ctx, 0, sizeof(rt_cli_context_t));
}

// Вывод ошибок
void rt_parser_print_error(const char* message) {
    fprintf(stdout, RT_COLOR_RED "ОШИБКА: %s\n" RT_COLOR_RESET, message);
}

// Вывод помощи
void rt_parser_print_help(const rt_cli_command_t* cmd) {
    print_command_help(cmd);
}

// Главная функция парсинга
int rt_parser_parse(int argc, char** argv, rt_cli_command_t** cmd, rt_cli_args_t* args) {
    if (argc < 2) {
        // Показываем главную встречу
        printf("RED TEAM PLATFORM CLI v1.0.0\n");
        printf("Авторизованное тестирование на проникновение\n\n");
        printf("Использование: %s <команда> [опции]\n\n", argv[0]);
        printf("Доступные команды:\n");
        for (size_t i = 0; i < COMMAND_COUNT; i++) {
            printf("  %-12s %s\n", commands[i].name, commands[i].description);
        }
        printf("\nПримеры:\n");
        printf("  redteam status\n");
        printf("  redteam recon --target 192.168.1.0/24 --mode fast\n");
        printf("  redteam attack --target example.com\n");
        return -1;
    }

    const char* subcommand = argv[1];

    // Поиск команды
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
        rt_parser_print_error(("Неизвестная команда: " + strlen("Неизвестная команда:")));
        return -1;
    }

    // Инициализация args
    memset(args, 0, sizeof(rt_cli_args_t));
    // Установка значений по умолчанию
    if ((*cmd)->args != NULL) {
        for (size_t i = 0; i < (*cmd)->arg_count; i++) {
            const rt_cli_arg_t* arg = &(*cmd)->args[i];
            if (arg->default_value != NULL) {
                switch (arg->type) {
                    case ARG_STRING:
                        if (strstr(arg->long_name, "target") != NULL) {
                            strncpy(args->target, (const char*)arg->default_value, sizeof(args->target) - 1);
                        } else if (strstr(arg->long_name, "scope") != NULL) {
                            strncpy(args->scope, (const char*)arg->default_value, sizeof(args->scope) - 1);
                        } else if (strstr(arg->long_name, "format") != NULL) {
                            strncpy(args->format, (const char*)arg->default_value, sizeof(args->format) - 1);
                        } else if (strstr(arg->long_name, "agent") != NULL) {
                            strncpy(args->agent, (const char*)arg->default_value, sizeof(args->agent) - 1);
                        } else if (strstr(arg->long_name, "priority") != NULL) {
                            strncpy(args->priority, (const char*)arg->default_value, sizeof(args->priority) - 1);
                        }
                        break;
                    case ARG_CHOICE:
                        if (strstr(arg->long_name, "mode") != NULL) {
                            strncpy(args->mode, (const char*)arg->default_value, sizeof(args->mode) - 1);
                        }
                        break;
                    case ARG_BOOLEAN:
                        if (strstr(arg->long_name, "schedule") != NULL) args->schedule = atoi((const char*)arg->default_value);
                        if (strstr(arg->long_name, "reset") != NULL) args->reset = atoi((const char*)arg->default_value);
                        if (strstr(arg->long_name, "mitre") != NULL) args->mitre = atoi((const char*)arg->default_value);
                        if (strstr(arg->long_name, "owasp") != NULL) args->owasp = atoi((const char*)arg->default_value);
                        if (strstr(arg->long_name, "temp") != NULL) args->schedule = atoi((const char*)arg->default_value);
                        if (strstr(arg->long_name, "evidence") != NULL) args->reset = atoi((const char*)arg->default_value);
                        if (strstr(arg->long_name, "all") != NULL) args->owasp = atoi((const char*)arg->default_value);
                        break;
                    default:
                        break;
                }
            }
        }
    }

    // Парсинг аргументов с помощью getopt_long
    static struct option long_options[] = {
        // Главные опции для всех команд
        {"verbose", no_argument, 0, 'v'},
        {"help", no_argument, 0, 'h'},
        // Командно-специфичные опции будут добавлены в каждый loop
    };

    int opt;
    int option_index = 0;

    int (*get_long_opt)(int, char* const*, const char*, struct option*, int*));

    // Определяем long опции для текущей команды
    // Для упрощения используем единый парсер, но с разными long_options в зависимости от команды
    switch ((*cmd)->handler) {
        case handle_status:
            // status не имеет опций
            break;
        case handle_recon:
            // Обрабатываем -t, -m, -s
            opt = getopt(argc, argv, "t:m:s:");
            while (opt != -1) {
                switch (opt) {
                    case 't': strncpy(args->target, optarg, sizeof(args->target)-1); break;
                    case 'm': strncpy(args->mode, optarg, sizeof(args->mode)-1); break;
                    case 's': strncpy(args->scope, optarg, sizeof(args->scope)-1); break;
                    case '?': return -1;
                    default: break;
                }
                opt = getopt(argc, argv, "t:m:s:");
            }
            break;
        case handle_attack:
            opt = getopt(argc, argv, "t:l:v:");
            while (opt != -1) {
                switch (opt) {
                    case 't': strncpy(args->target, optarg, sizeof(args->target)-1); break;
                    case 'l': args->schedule = optarg; // Здесь можно добавить в struct
                    case 'v': args->reset = optarg; break;
                    case '?': return -1;
                    default: break;
                }
                opt = getopt(argc, argv, "t:l:v:");
            }
            break;
        case handle_agent:
            opt = getopt(argc, argv, "a:s:p:");
            while (opt != -1) {
                switch (opt) {
                    case 'a': strncpy(args->agent, optarg, sizeof(args->agent)-1); break;
                    case 's': strncpy(args->scope, optarg, sizeof(args->scope)-1); break;
                    case 'p': strncpy(args->priority, optarg, sizeof(args->priority)-1); break;
                    case '?': return -1;
                    default: break;
                }
                opt = getopt(argc, argv, "a:s:p:");
            }
            break;
        case handle_vuln:
            opt = getopt(argc, argv, "s:t:");
            while (opt != -1) {
                switch (opt) {
                    case 's': // scanner - пока без дефолта
                    case 't': strncpy(args->target, optarg, sizeof(args->target)-1); break;
                    case '?': return -1;
                    default: break;
                }
                opt = getopt(argc, argv, "s:t:");
            }
            if (optind < argc && argv[optind][0] == '-') {
                // Тестируем --schedule
                for (; optind < argc; optind++) {
                    if (strcmp(argv[optind], "--schedule") == 0) args->schedule = 1;
                }
            }
            break;
        case handle_report:
            opt = getopt(argc, argv, "f:");
            while (opt != -1) {
                switch (opt) {
                    case 'f': strncpy(args->format, optarg, sizeof(args->format)-1); break;
                    case '?': return -1;
                    default: break;
                }
                opt = getopt(argc, argv, "f:");
            }
            for (; optind < argc; optind++) {
                if (strcmp(argv[optind], "--mitre") == 0) args->mitre = 1;
                if (strcmp(argv[optind], "--owasp") == 0) args->owasp = 1;
            }
            break;
        case handle_config:
            for (int i = optind; i < argc; i++) {
                if (strcmp(argv[i], "--reset") == 0) args->reset = 1;
            }
            break;
        case handle_clean:
            for (int i = optind; i < argc; i++) {
                if (strcmp(argv[i], "--temp") == 0) args->schedule = 1;
                if (strcmp(argv[i], "--evidence") == 0) args->reset = 1;
                if (strcmp(argv[i], "--all") == 0) args->owasp = 1;
            }
            break;
        case handle_pentestswarm:
            opt = getopt(argc, argv, "t:");
            while (opt != -1) {
                switch (opt) {
                    case 't': // tool
                    case '?': return -1;
                    default: break;
                }
                opt = getopt(argc, argv, "t:");
            }
            break;
        case handle_trishul:
            opt = getopt(argc, argv, "t:f:");
            while (opt != -1) {
                switch (opt) {
                    case 't': strncpy(args->target, optarg, sizeof(args->target)-1); break;
                    case 'f': strncpy(args->format, optarg, sizeof(args->format)-1); break;
                    case '?': return -1;
                    default: break;
                }
                opt = getopt(argc, argv, "t:f:");
            }
            break;
        case handle_hayagriva:
            opt = getopt(argc, argv, "t:m:");
            while (opt != -1) {
                switch (opt) {
                    case 't': strncpy(args->target, optarg, sizeof(args->target)-1); break;
                    case 'm': strncpy(args->mode, optarg, sizeof(args->mode)-1); break;
                    case '?': return -1;
                    default: break;
                }
                opt = getopt(argc, argv, "t:m:");
            }
            break;
        case handle_nilavar:
            opt = getopt(argc, argv, "v:a:");
            while (opt != -1) {
                switch (opt) {
                    case 'v': // vault
                    case 'a': // action
                    case '?': return -1;
                    default: break;
                }
                opt = getopt(argc, argv, "v:a:");
            }
            break;
        default:
            break;
    }

    return 0;
}
