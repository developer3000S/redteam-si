/**
 * @file main.c
 * @brief RED TEAM PLATFORM - C Implementation
 * @version 1.0.0
 * @author Red Team
 * @platform Linux, macOS, Windows
 */

#include "cli.h"
#include "utils.h"
#include "platform.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>

// Program metadata
static const char *VERSION = "1.0.0";
static const char *NAME = "redteam";
static const char *DESCRIPTION = "RED TEAM PLATFORM - C Implementation";

// Globals
static int g_keep_running = 1;

// Signal handler
static void signal_handler(int sig) {
    if (g_keep_running && sig != SIGINT) return;
    printf(COLOR_YELLOW "\nSignal received - exiting...\n" COLOR_NC);
    g_keep_running = 0;
    exit(0);
}

// Print usage
static void print_usage(FILE *out) {
    fprintf(out, "Usage: %s [command] [options]\n", NAME);
    fprintf(out, "\n");
    fprintf(out, "Main command:\n");
    fprintf(out, "  status      - Статус системы и всех модулей\n");
    fprintf(out, "  recon       - Запуск разведки и сбора информации\n");
    fprintf(out, "  attack      - Запуск офенсивных инструментов\n");
    fprintf(out, "  agents      - Управление автономными ИИ-агентами\n");
    fprintf(out, "  vuln        - Управление уязвимостями\n");
    fprintf(out, "  report      - Генерация отчетов\n");
    fprintf(out, "  config      - Управление конфигурацией\n");
    fprintf(out, "  clean       - Очистка временных файлов\n");
    fprintf(out, "  help        - Показать эту справку\n");
    fprintf(out, "  version     - Версия платформы\n");
    fprintf(out, "\n");
    fprintf(out, "Examples:\n");
    fprintf(out, "  %s status\n", NAME);
    fprintf(out, "  %s recon -t 192.168.1.0/24 -m fast\n", NAME);
    fprintf(out, "  %s agent run strix --scope in\n", NAME);
    fprintf(out, "  %s report generate -f pdf --mitre\n", NAME);
    fprintf(out, "\n");
    fprintf(out, "Options:\n");
    fprintf(out, "  --config <file>  - Load configuration from file\n");
    fprintf(out, "  --verbose        - Verbose output\n");
    fprintf(out, "  --quiet          - Quiet output\n");
    fprintf(out, "  --debug        Enable debug logging\n");
    fprintf(out, "  --help         - Show this help\n");
    fprintf(out, "  --version      - Show version\n");
    fprintf(out, "\n");
}

// Parse global options
static int parse_global_options(int argc, char **argv, int *skip_argc) {
    static const struct option long_options[] = {
        {"config", required_argument, 0, 'c'},
        {"verbose", no_argument, 0, 'v'},
        {"quiet", no_argument, 0, 'q'},
        {"debug", no_argument, 0, 'd'},
        {"help", no_argument, 0, 'h'},
        {"version", no_argument, 0, 'V'},
        {0, 0, 0, 0}
    };

    int opt;
    int option_index = 0;

    *skip_argc = 1;  // Skip program name
    while ((opt = getopt_long(argc, argv, "c:vqdDVh", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'c':
                // Override config path
                if (optarg) {
                    snprintf(g_cli.config_path, sizeof(g_cli.config_path), "%s", optarg);
                }
                break;
            case 'v':
                g_cli.verbose = 1;
                break;
            case 'q':
                g_cli.quiet = 1;
                break;
            case 'd':
                init_logging(LOG_DEBUG);
                break;
            case 'h':
            case '?':
            case 0:
                print_usage(stdout);
                return 0;
            case 'V':
                printf("RED TEAM PLATFORM %s\n", VERSION);
                printf("Build: C11 implementation\n");
                printf("Platform: %s/%s\n", get_os_name(), get_os_arch());
                return 0;
            default:
                print_usage(stderr);
                return -1;
        }
        (*skip_argc)++;
    }
    return 0;
}

// Execute actual command
static int execute_command(const char *cmd, char **argv) {
    if (!cmd || !argv) return -1;

    // Execute command via cli_execute_command
    return cli_execute_command(cmd, argv);
}

// Main entry point
int main(int argc, char **argv) {
    int init_result = -1;
    int command_exit = 0;

    // Set signal handlers
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    // Print header if not dark mode
    if (!g_cli.quiet) {
        print_banner(VERSION);
    }

    // Parse global options
    int consumed = 0;
    if (parse_global_options(argc, argv, &consumed) != 0) {
        return command_exit;
    }

    // Proceed if not done
    if (consumed && consumed >= argc) {
        return 0;
    }

    // Initialize CLI
    if ((init_result = cli_init(argc - consumed, argv + consumed)) != 0) {
        LOG_ERROR("Failed to initialize CLI");
        return 1;
    }

    // Process command line arguments
    command_exit = cli_process_args(argc - consumed, argv + consumed);

    // Cleanup
    config_free(&g_cli.config);
    cli_init(0, NULL);

    return command_exit;
}
