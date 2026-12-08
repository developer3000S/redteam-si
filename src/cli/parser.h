#ifndef REDTEAM_PARSER_H
#define REDTEAM_PARSER_H

#include "config.h"
#include "redteam.h"
#include <stddef.h>

// Типы аргументов командной строки
typedef enum rt_arg_type {
    ARG_STRING,
    ARG_INTEGER,
    ARG_BOOLEAN,
    ARG_CHOICE
} rt_arg_type_t;

// Вариант для choices
typedef struct rt_choice_option {
    const char* value;
    const char* description;
} rt_choice_option_t;

// Структура аргумента команды
typedef struct rt_cli_arg {
    const char* short_name; // -t, -m, -s и т.д.
    const char* long_name;  // --target, --mode, --scope
    rt_arg_type_t type;
    int required;
    void* default_value;
    const char* description; // Описание аргумента
    // Для ARG_CHOICE:
    const rt_choice_option_t* options; // Варианты выбора
    size_t option_count;     // Количество вариантов
} rt_cli_arg_t;

// Структура аргументов команды
typedef struct rt_cli_args {
    char target[256];
    char mode[64];
    char scope[256];
    int port;
    int schedule;
    int reset;
    char format[64];
    int mitre;
    int owasp;
    char agent[64];
    char priority[64];
    int verbose;
    // Для других аргументов можно добавить больше полей
} rt_cli_args_t;

// Структура команды
typedef struct rt_cli_command {
    const char* name;
    const char* description;
    const rt_cli_arg_t* args;
    size_t arg_count;
    void (*handler)(const rt_cli_args_t* args);
} rt_cli_command_t;

// Структура контекста парсера
typedef struct rt_cli_context {
    int verbose;
    char config_path[PATH_MAX];
    rt_config_t* config;
} rt_cli_context_t;

// Функции парсера
int rt_parser_init(rt_cli_context_t* ctx);
int rt_parser_parse(int argc, char** argv, rt_cli_command_t** cmd, rt_cli_args_t* args);
void rt_parser_cleanup(rt_cli_context_t* ctx);

// Вспомогательные функции
const char* rt_get_arg_value(const rt_cli_arg_t* arg, const rt_cli_args_t* args);
int rt_validate_args(const rt_cli_command_t* cmd, const rt_cli_args_t* args);
void rt_parser_print_help(const rt_cli_command_t* cmd);
void rt_parser_print_error(const char* message);

#endif // REDTEAM_PARSER_H
