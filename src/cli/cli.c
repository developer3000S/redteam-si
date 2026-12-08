#include "parser.h"
#include "commands.h"
#include "redteam.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

// Функции-обработчики
void handle_status(const rt_cli_args_t* args);
void handle_recon(const rt_cli_args_t* args);
void handle_attack(const rt_cli_args_t* args);
void handle_agent(const rt_cli_args_t* args);
void handle_vuln(const rt_cli_args_t* args);
void handle_report(const rt_cli_args_t* args);
void handle_config(const rt_cli_args_t* args);
void handle_clean(const rt_cli_args_t* args);
void handle_pentestswarm(const rt_cli_args_t* args);
void handle_trishul(const rt_cli_args_t* args);
void handle_hayagriva(const rt_cli_args_t* args);
void handle_nilavar(const rt_cli_args_t* args);

// Обработка Ctrl+C
static void signal_handler(int sig) {
    printf("\n%s❌ Прервано пользователем%s\n", RT_COLOR_RED, RT_COLOR_RESET);
    exit(130);
}

// Главная функция
int main(int argc, char* argv[]) {
    // Установка обработчика сигнала
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    // Инициализация парсера
    rt_cli_context_t ctx;
    if (rt_parser_init(&ctx) != 0) {
        fprintf(stdout, RT_COLOR_RED "Ошибка инициализации CLI\n" RT_COLOR_RESET);
        return 1;
    }

    // Инициализация ядра
    rt_init(argc, argv, 0);

    // Проверка аргументов
    if (argc < 2) {
        print_banner();
        rt_parser_cleanup(&ctx);
        rt_cleanup();
        return 0;
    }

    // Парсинг
    rt_cli_command_t* cmd = NULL;
    rt_cli_args_t args = {0};

    int rc = rt_parser_parse(argc, argv, &cmd, &args);
    if (rc != 0) {
        rt_parser_cleanup(&ctx);
        rt_cleanup();
        return rc;
    }

    if (cmd == NULL) {
        print_banner();
        rt_parser_cleanup(&ctx);
        rt_cleanup();
        return 0;
    }

    // Запуск соответствующего обработчика
    printf("\n");
    cmd->handler(&args);
    printf("\n");

    // Очистка
    rt_parser_cleanup(&ctx);
    rt_cleanup();

    return 0;
}
