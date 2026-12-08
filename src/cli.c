/**
 * @file cli.c
 * @brief Command-line interface implementation for RED TEAM PLATFORM
 */

#include "cli.h"
#include "utils.h"
#include "platform.h"
#include "network.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global CLI context
CliContext g_cli = {0};

// Command table
static const CliCommand commands[] = {
    {"status", "Отображение статуса всех модулей системы", cmd_status},
    {"recon", "Запуск разведки и сбора информации", cmd_recon},
    {"attack", "Запуск офенсивных инструментов", cmd_attack},
    {"agents", "Управление автономными ИИ-агентами", cmd_agents},
    {"vuln", "Управление уязвимостями", cmd_vuln},
    {"report", "Генерация отчетов", cmd_report},
    {"config", "Управление конфигурацией", cmd_config},
    {"clean", "Очистка временных файлов", cmd_clean},
    {"help", "Показать справку", cmd_help},
    {"version", "Версия платформы", cmd_version},
    {NULL, NULL, NULL}
};

// Color codes (ANSI)
static const int ANSI_RED = 31;
static const int ANSI_GREEN = 32;
static const int ANSI_YELLOW = 33;
static const int ANSI_BLUE = 34;
static const int ANSI_CYAN = 36;
static const int ANSI_MAGENTA = 35;

int cli_init(int argc, char **argv) {
    memset(&g_cli, 0, sizeof(g_cli));
    g_cli.interactive = 1;  // Assume terminal
    g_cli.verbose = 0;
    strcpy(g_cli.output_format, "table");
    
    // Get config path
    get_default_config_path(g_cli.config_path, sizeof(g_cli.config_path));
    
    // Load configuration
    if (config_load(&g_cli.config, g_cli.config_path) == 0) {
        LOG_INFO("Configuration loaded from: %s", g_cli.config_path);
    } else {
        config_init(&g_cli.config);
        LOG_INFO("Using default configuration");
    }
    
    return 0;
}

int cli_process_args(int argc, char **argv) {
    if (argc < 2) {
        cli_print_help();
        return 0;
    }
    
    const char *cmd = argv[1];
    char **args = &argv[2];
    
    // Handle subcommands for agents
    if (strcmp(cmd, "agent") == 0) {
        if (argc < 3) {
            LOG_ERROR("agent command requires subcommand (run, list, stop)");
            return -1;
        }
        if (strcmp(args[0], "run") == 0) return cmd_agent_run(argc - 2, &argv[2]);
        if (strcmp(args[0], "list") == 0) return cmd_agent_list(argc - 2, &argv[2]);
        if (strcmp(args[0], "stop") == 0) return cmd_agent_stop(argc - 2, &argv[2]);
        LOG_ERROR("Unknown agent subcommand: %s", args[0]);
        return -1;
    }
    
    return cli_execute_command(cmd, args);
}

int cli_execute_command(const char *cmd, char **args) {
    for (int i = 0; commands[i].name != NULL; i++) {
        if (strcmp(commands[i].name, cmd) == 0) {
            return commands[i].handler(argc, &g_cli.argv[0]);
        }
    }
    
    LOG_ERROR("Unknown command: %s", cmd);
    cli_print_help();
    return -1;
}

int cmd_status(int argc, char **argv) {
    LOG_INFO(" Comedy status");
    
    const char *command = "redteam status";
    char output[4096];
    
    int rc = execute_command(command, output, sizeof(output));
    if (rc != 0) {
        LOG_ERROR("status command failed with code %d", rc);
    }
    printf("%s", output);
    
    return rc;
}

int cmd_recon(int argc, char **argv) {
    char target[256] = {0};
    char mode[64] = "fast";
    char scope[64] = "*";
    
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--target") == 0 || strcmp(argv[i], "-t") == 0) {
            if (i + 1 < argc) strncpy(target, argv[++i], sizeof(target) - 1);
        } else if (strcmp(argv[i], "--mode") == 0 || strcmp(argv[i], "-m") == 0) {
            if (i + 1 < argc) strncpy(mode, argv[++i], sizeof(mode) - 1);
        } else if (strcmp(argv[i], "--scope") == 0 || strcmp(argv[i], "-s") == 0) {
            if (i + 1 < argc) strncpy(scope, argv[++i], sizeof(scope) - 1);
        }
    }
    
    if (strcmp(mode, "fast") && strcmp(mode, "full")) {
        fprintf(stderr, "Unknown mode: %s (use 'fast' or 'full')\n", mode);
        return -1;
    }
    
    LOG_INFO(" Recon: target=%s, mode=%s, scope=%s", target, mode, scope);
    
    // Build command to call external recon tools
    char cmd[1024];
    if (strlen(target) > 0) {
        snprintf(cmd, sizeof(cmd), 
                 "echo 'Executing recon for target %s with mode %s' && "
                 "type nmap >/dev/null 2>&1 && nmap -sC -sV %s 2>/dev/null || "
                 "echo 'nmap not available'",
                 target, mode, target);
    } else {
        snprintf(cmd, sizeof(cmd), 
                 "echo 'No target specified, scanning all local networks...' && "
                 "nmap -sC -sV -sn 192.168.1.0/24 2>/dev/null || "
                 "echo 'nmap not available'");
    }
    
    char output[4096];
    int rc = execute_command(cmd, output, sizeof(output));
    printf("%s", output);
    
    return rc;
}

int cmd_attack(int argc, char **argv) {
    char target[256] = {0};
    char tool[64] = "all";
    
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--target") == 0 || strcmp(argv[i], "-t") == 0) {
            if (i + 1 < argc) strncpy(target, argv[++i], sizeof(target) - 1);
        } else if (strcmp(argv[i], "--tool") == 0 || strcmp(argv[i], "-l") == 0) {
            if (i + 1 < argc) strncpy(tool, argv[++i], sizeof(tool) - 1);
        }
    }
    
    if (strlen(target) == 0) {
        fprintf(stderr, "Error: target is required\n");
        return -1;
    }
    
    LOG_INFO(" Attack: target=%s, tool=%s", target, tool);
    
    // Simple command execution
    char cmd[512];
    snprintf(cmd, sizeof(cmd), 
             "echo 'Executing attack tool %s against %s' && "
             "echo 'External command execution required' && "
             "echo 'Target: %s'",
             tool, target, target);
    
    char output[4096];
    int rc = execute_command(cmd, output, sizeof(output));
    printf("%s", output);
    
    return rc;
}

int cmd_agents(int argc, char **argv) {
    char agent[64] = "strix";
    char scope[64] = "in";
    char priority[16] = "normal";
    
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--agent") == 0 || strcmp(argv[i], "-a") == 0) {
            if (i + 1 < argc) strncpy(agent, argv[++i], sizeof(agent) - 1);
        } else if (strcmp(argv[i], "--scope") == 0 || strcmp(argv[i], "-s") == 0) {
            if (i + 1 < argc) strncpy(scope, argv[++i], sizeof(scope) - 1);
        } else if (strcmp(argv[i], "--priority") == 0 || strcmp(argv[i], "-p") == 0) {
            if (i + 1 < argc) strncpy(priority, argv[++i], sizeof(priority) - 1);
        }
    }
    
    LOG_INFO(" Agent: name=%s, scope=%s, priority=%s", agent, scope, priority);
    
    char cmd[512];
    snprintf(cmd, sizeof(cmd),
             "echo 'Agent command: %s' && "
             "echo 'Scope: %s, Priority: %s'",
             agent, scope, priority);
    
    char output[4096];
    int rc = execute_command(cmd, output, sizeof(output));
    printf("%s", output);
    
    return rc;
}

int cmd_agent_run(int argc, char **argv) {
    // Delegate to agents command
    return cmd_agents(argc, argv);
}

int cmd_agent_list(int argc, char **argv) {
    LOG_INFO(" Agents list");
    
    // List available agents
    const char *agent_list[] = {"strix", "aegis", "cai", "clawfast", "cybersentinel"};
    size_t agent_count = sizeof(agent_list) / sizeof(agent_list[0]);
    
    printf("Available agents:\n");
    for (size_t i = 0; i < agent_count; i++) {
        printf("  - %s\n", agent_list[i]);
    }
    
    return 0;
}

int cmd_agent_stop(int argc, char **argv) {
    char agent[64] = "strix";
    
    if (argc > 0) {
        strncpy(agent, argv[0], sizeof(agent) - 1);
    }
    
    LOG_INFO(" Stopping agent: %s", agent);
    
    char cmd[256];
    snprintf(cmd, sizeof(cmd),
             "echo 'Stopping agent %s' && "
             "echo 'External command execution required'",
             agent);
    
    char output[4096];
    int rc = execute_command(cmd, output, sizeof(output));
    printf("%s", output);
    
    return rc;
}

int cmd_vuln(int argc, char **argv) {
    char scanner[64] = "vulnpilot";
    char target[256] = {0};
    int schedule = 0;
    
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--scanner") == 0 || strcmp(argv[i], "-s") == 0) {
            if (i + 1 < argc) strncpy(scanner, argv[++i], sizeof(scanner) - 1);
        } else if (strcmp(argv[i], "--target") == 0 || strcmp(argv[i], "-t") == 0) {
            if (i + 1 < argc) strncpy(target, argv[++i], sizeof(target) - 1);
        } else if (strcmp(argv[i], "--schedule") == 0 || strcmp(argv[i], "-sc") == 0) {
            schedule = 1;
        }
    }
    
    LOG_INFO(" Vulnerability scan: scanner=%s, target=%s, schedule=%d",
             scanner, target, schedule);
    
    char cmd[512];
    if (strlen(target) > 0) {
        snprintf(cmd, sizeof(cmd),
                 "echo 'Scanning %s with %s' && "
                 "echo 'External scanner command required'",
                 target, scanner);
    } else {
        snprintf(cmd, sizeof(cmd),
                 "echo 'No target specified, using configured targets' && "
                 "echo 'External scanner command required'");
    }
    
    char output[4096];
    int rc = execute_command(cmd, output, sizeof(output));
    printf("%s", output);
    
    return rc;
}

int cmd_report(int argc, char **argv) {
    char format[16] = "pdf";
    int mitre = 1;
    int owasp = 1;
    
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--format") == 0 || strcmp(argv[i], "-f") == 0) {
            if (i + 1 < argc) {
                strncpy(format, argv[++i], sizeof(format) - 1);
                // Validate format
                if (strcmp(format, "pdf") && strcmp(format, "html") &&
                    strcmp(format, "json") && strcmp(format, "markdown")) {
                    fprintf(stderr, "Unknown format: %s (use pdf, html, json, markdown)\n", format);
                    return -1;
                }
            }
        } else if (strcmp(argv[i], "--mitre") == 0 || strcmp(argv[i], "-m") == 0) {
            mitre = !mitre;
        } else if (strcmp(argv[i], "--owasp") == 0 || strcmp(argv[i], "-o") == 0) {
            owasp = !owasp;
        }
    }
    
    LOG_INFO(" Generate report: format=%s, mitre=%d, owasp=%d",
             format, mitre, owasp);
    
    char cmd[512];
    snprintf(cmd, sizeof(cmd),
             "echo 'Generating %s report with MITRE ATT&CK=%d and OWASP=%d' && "
             "echo 'External report generation command required'",
             format, mitre, owasp);
    
    char output[4096];
    int rc = execute_command(cmd, output, sizeof(output));
    printf("%s", output);
    
    return rc;
}

int cmd_config(int argc, char **argv) {
    char action[32] = "show";
    char path[256] = {0};
    int reset = 0;
    
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--show") == 0) {
            action[0] = 's'; action[1] = 'h'; action[2] = 'o'; action[3] = '\0';
        } else if (strcmp(argv[i], "--edit") == 0) {
            action[0] = 'e'; action[1] = 'd'; action[2] = 'i'; action[3] = '\0';
        } else if (strcmp(argv[i], "--reset") == 0 || strcmp(argv[i], "--r") == 0) {
            reset = 1;
        } else if (strcmp(argv[i], "--path") == 0 || strcmp(argv[i], "-p") == 0) {
            if (i + 1 < argc) strncpy(path, argv[++i], sizeof(path) - 1);
        }
    }
    
    if (strlen(path) == 0) {
        strncpy(path, g_cli.config_path, sizeof(path) - 1);
    }
    
    LOG_INFO(" Config: action=%s, path=%s, reset=%d", action, path, reset);
    
    char cmd[512];
    if (reset) {
        snprintf(cmd, sizeof(cmd), "echo 'Resetting configuration' && "
                 "echo 'Will create new config at %s'", cmd);
    } else if (strcmp(action, "show") == 0) {
        snprintf(cmd, sizeof(cmd), "echo 'Showing configuration from %s' && "
                 "cat %s 2>/dev/null || echo 'Config file not found'", path, path);
    } else if (strcmp(action, "edit") == 0) {
        snprintf(cmd, sizeof(cmd), "echo 'Opening editor for %s' && "
                 "command -v nano >/dev/null 2>&1 && nano %s || echo 'Nano not available'",
                 path, path);
    }
    
    char output[4096];
    int rc = execute_command(cmd, output, sizeof(output));
    printf("%s", output);
    
    return rc;
}

int cmd_clean(int argc, char **argv) {
    int temp = 1;
    int evidence = 0;
    int all = 0;
    
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "--temp") == 0) {
            temp = 1;
        } else if (strcmp(argv[i], "--evidence") == 0) {
            evidence = 1;
        } else if (strcmp(argv[i], "--all") == 0) {
            all = 1;
        }
    }
    
    LOG_INFO(" Clean: temp=%d, evidence=%d, all=%d", temp, evidence, all);
    
    char cmd[512];
    if (all) {
        snprintf(cmd, sizeof(cmd), "echo 'Performing full cleanup' && "
                 "find /tmp -name 'redteam-*' -mmin +60 -delete 2>/dev/null && "
                 "echo 'Cleanup completed'");
    } else {
        snprintf(cmd, sizeof(cmd), "echo 'Cleaning temporary files' && "
                 "find /tmp -name 'redteam-*' -mmin +60 -delete 2>/dev/null && "
                 "echo 'Temporary files cleaned'");
    }
    
    char output[4096];
    int rc = execute_command(cmd, output, sizeof(output));
    printf("%s", output);
    
    return rc;
}

int cmd_help(int argc, char **argv) {
    cli_print_help();
    return 0;
}

int cmd_version(int argc, char **argv) {
    printf("RED TEAM PLATFORM v1.0.0\n");
    printf("Build: C11 implementation\n");
    printf("Platform: %s/%s\n", get_os_name(), get_os_arch());
    if (config_is_loaded(&g_cli.config)) {
        printf("Config: %s\n", g_cli.config_path);
    }
    return 0;
}

void cli_print_header() {
    print_banner("1.0.0");
}

void cli_print_help() {
    cli_print_header();
    
    printf("\n  %s", COLOR_YELLOW "ПОДРОБНАЯ СПРАВКА:" COLOR_NC "\n");
    printf("    redteam <команда> --help    Показать детальную справку по команде\n");
    printf("\n  %sСИСТЕМНЫЕ КОМАНДЫ:%s\n", COLOR_CYAN, COLOR_NC);
    printf("    redteam status              Статус всех модулей\n");
    printf("    redteam clean --all         Полная очистка системы\n");
    printf("\n  %sСИСТЕМНЫЕ КОМАНДЫ:%s\n", COLOR_CYAN, COLOR_NC);
    printf("    redteam reload              Перезагрузить конфигурацию\n");
    printf("    redteam version             Версия платформы\n");
    printf("    redteam help                Показать эту справку\n");
    
    // Additional help text
    printf("\n  %sПРИМЕРЫ:%s\n", COLOR_CYAN, COLOR_NC);
    printf("    redteam status\n");
    printf("    redteam recon -t 192.168.1.0/24 -m fast\n");
    printf("    redteam attack -t example.com -l sqlmap\n");
    printf("    redteam agent run strix --scope in\n");
    printf("    redteam report generate -f pdf --mitre --owasp\n");
    printf("    redteam config --edit\n\n");
}

void output_result(const char *format, int result, const char *message) {
    if (result == 0) {
        printf(COLOR_GREEN "✓ %s" COLOR_NC "\n", message);
    } else {
        printf(COLOR_RED "✗ %s" COLOR_NC "\n", message);
    }
}

void output_json(const char *key, const char *value) {
    printf("\"%s\": \"%s\"", key, value);
}

void output_table(const char **headers, int col_widths, const char **rows, int row_count) {
    // Simple table printing
    printf("\n");
    // Header row
    for (int i = 0; headers[i] && i < 8; i++) {
        printf("%*s", col_widths[i], headers[i]);
    }
    printf("\n");
    
    // Separator
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < col_widths[i]; j++) printf("-");
    }
    printf("\n");
    
    // Data rows (simplified)
    printf("%s\n", rows[0]);
}

void cli_print_colored(const char *text, int color_code) {
    printf("\033[%dm%s\033[0m", color_code, text);
}

void cli_spinner_start(int duration_ms) {
    // Should implement a spinner
}

void cli_spinner_stop(int success) {
    // Should stop spinner
}
