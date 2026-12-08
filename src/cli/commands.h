#ifndef REDTEAM_COMMANDS_H
#define REDTEAM_COMMANDS_H

#include "parser.h"
#include "config.h"

// Обработчики команд - все из parser.c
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

// Вспомогательные функции
const char* get_version_string();
void print_banner();
void print_command_not_implemented(const char* cmd);

#endif // REDTEAM_COMMANDS_H
