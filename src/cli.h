/**
 * @file cli.h
 * @brief Command-line interface layer for RED TEAM PLATFORM
 */

#ifndef REDTEAM_CLI_H
#define REDTEAM_CLI_H

#include "config.h"
#include <stdbool.h>

// Command handler types
typedef struct {
    const char *name;
    const char *description;
    int (*handler)(int argc, char **argv);
} CliCommand;

// CLI context
typedef struct {
    RedTeamConfig config;
    char config_path[256];
    int verbose;
    int quiet;
    char output_format[16];  // json, table, yaml, etc.
    int interactive;
} CliContext;

// Global CLI context
extern CliContext g_cli;

/**
 * @brief Initialize the CLI subsystem
 * @param argc command line args count
 * @param argv command line args
 * @return 0 on success, -1 on failure
 */
int cli_init(int argc, char **argv);

/**
 * @brief Process command line arguments
 * @param argc command line args count
 * @param argv command line args
 * @return 0 on success, -1 on failure
 */
int cli_process_args(int argc, char **argv);

/**
 * @brief Print the main banner
 */
void cli_print_header();

/**
 * @brief Print help message
 */
void cli_print_help();

/**
 * @brief Execute a CLI command
 * @param cmd command name
 * @param args remaining arguments
 * @return 0 on success, -1 on failure
 */
int cli_execute_command(const char *cmd, char **args);

/**
 * @brief Get the list of available commands
 */
int cli_list_commands();

// Command handlers
int cmd_status(int argc, char **argv);
int cmd_recon(int argc, char **argv);
int cmd_attack(int argc, char **argv);
int cmd_agents(int argc, char **argv);
int cmd_vuln(int argc, char **argv);
int cmd_report(int argc, char **argv);
int cmd_config(int argc, char **argv);
int cmd_clean(int argc, char **argv);
int cmd_help(int argc, char **argv);
int cmd_version(int argc, char **argv);

// Command shortcuts
int cmd_agent_run(int argc, char **argv);
int cmd_agent_list(int argc, char **argv);
int cmd_agent_stop(int argc, char **argv);

// Output functions
void output_result(const char *format, int result, const char *message);
void output_json(const char *key, const char *value);
void output_table(const char **headers, int col_widths, const char **rows, int row_count);

void cli_print_colored(const char *text, int color_code);
void cli_spinner_start(int duration_ms);
void cli_spinner_stop(int success);

#endif // REDTEAM_CLI_H
