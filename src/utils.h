/**
 * @file utils.h
 * @brief General utility functions for RED TEAM PLATFORM
 */

#ifndef REDTEAM_UTILS_H
#define REDTEAM_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdarg.h>

// Color codes for terminal output (ANSI)
#ifndef WIN32
    #define COLOR_RED     "\033[0;31m"
    #define COLOR_GREEN   "\033[0;32m"
    #define COLOR_YELLOW  "\033[1;33m"
    #define COLOR_BLUE    "\033[0;34m"
    #define COLOR_CYAN    "\033[0;36m"
    #define COLOR_MAGENTA "\033[0;35m"
    #define COLOR_NC      "\033[0m"  // No Color
#else
    // Windows ANSI support requires API calls
    #define COLOR_RED     ""
    #define COLOR_GREEN   ""
    #define COLOR_YELLOW  ""
    #define COLOR_BLUE    ""
    #define COLOR_CYAN    ""
    #define COLOR_MAGENTA ""
    #define COLOR_NC      ""
#endif

// Log levels
typedef enum {
    LOG_DEBUG  = 0,
    LOG_INFO   = 1,
    LOG_WARN   = 2,
    LOG_ERROR  = 3,
    LOG_FATAL  = 4
} LogLevel;

// Set log level globally
extern LogLevel g_log_level;

/**
 * @brief Initialize logging
 */
void init_logging(LogLevel level);

/**
 * @brief Set log level
 */
void set_log_level(LogLevel level);

/**
 * @brief Log a message with color and timestamp
 */
void log_message(LogLevel level, const char *format, ...);

// Convenience macros
#define LOG_DEBUG(...)  log_message(LOG_DEBUG, __VA_ARGS__)
#define LOG_INFO(...)   log_message(LOG_INFO, __VA_ARGS__)
#define LOG_WARN(...)   log_message(LOG_WARN, __VA_ARGS__)
#define LOG_ERROR(...)  log_message(LOG_ERROR, __VA_ARGS__)
#define LOG_FATAL(...)  log_message(LOG_FATAL, __VA_ARGS__)

/**
 * @brief Generate a random UUID
 * @param uuid_out buffer for output (37 chars minimum)
 */
void generate_uuid(char uuid_out[static 37]);

/**
 * @brief Get current timestamp as formatted string
 * @param format printf-style format (default "%Y-%m-%d %H:%M:%S")
 * @param buffer output buffer
 * @param size buffer size
 */
void get_timestamp(char *buffer, size_t size, const char *format);

/**
 * @brief Safe memory allocation with error checking
 */
void *safe_malloc(size_t size, const char *func_name);

/**
 * @brief Safe string duplicate
 */
char *safe_strdup(const char *str);

/**
 * @brief Append string to existing buffer
 */
char *string_append(char *buffer, size_t size, const char *str);

/**
 * @brief Check if terminal supports colors
 */
int terminal_supports_color();

/**
 * @brief Print colored output
 */
void print_colored(const char *text, const char *color);

/**
 * @brief Print banner to console
 */
void print_banner(const char *version);

/**
 * @brief Parse string into integer array (comma-separated)
 */
int parse_int_array(const char *str, int **arr, size_t *count);

/**
 * @brief Trim whitespace from string (in-place)
 */
char *trim_string(char *str);

/**
 * @brief Convert C path to cross-platform path (uses forward slashes on Unix)
 */
void normalize_path(char *path, size_t size);

#endif // REDTEAM_UTILS_H
