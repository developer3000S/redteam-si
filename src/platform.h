/**
 * @file platform.h
 * @brief Cross-platform abstraction layer for RED TEAM PLATFORM
 */

#ifndef REDTEAM_PLATFORM_H
#define REDTEAM_PLATFORM_H

// Platform-specific includes
#ifdef WIN32
    #include <windows.h>
    #include <process.h>
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #define FORK() ((pid_t)(-1))
    #define EXECVP(...) _execvp(__VA_ARGS__)
    #define _POSIX_
    #define PATH_MAX MAX_PATH
    #define S_ISSOCK(...) 0
    #define SIGPIPE SIGINT
    #define pipe(fds) _pipe(fds, _MAX_PATH, _O_BINARY)
#else
    #include <sys/types.h>
    #include <sys/wait.h>
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <netinet/in.h>
    #include <netdb.h>
    #include <unistd.h>
    #include <errno.h>
#endif

// Common platform types
typedef int pid_t;
typedef pid_t process_id_t;

/**
 * @brief Execute a command and capture output
 * @param cmd command to execute
 * @param output buffer to store output
 * @param output_size size of output buffer
 * @return 0 on success, -1 on failure
 */
int execute_command(const char *cmd, char *output, size_t output_size);

/**
 * @brief Execute a command asynchronously (spawn process)
 * @param argv NULL-terminated argument vector
 * @param pid pointer to store process ID
 * @return 0 on success, -1 on failure
 */
int spawn_process(char **argv, process_id_t *pid);

/**
 * @brief Wait for a process to complete
 * @param pid process ID
 * @param timeout timeout in milliseconds (0 = wait forever)
 * @return 0 on success, -1 on timeout/failure
 */
int wait_for_process(process_id_t pid, int timeout);

/**
 * @brief Kill a process
 * @param pid process ID
 * @return 0 on success, -1 on failure
 */
int kill_process(process_id_t pid);

/**
 * @brief Check if a file exists
 * @param path file path
 * @return 1 if exists, 0 if not, -1 on error
 */
int file_exists(const char *path);

/**
 * @brief Get the absolute path of a file
 * @param path input file path
 * @param buffer output buffer for absolute path
 * @param size buffer size
 * @return pointer to buffer if success, NULL if failure
 */
char *get_absolute_path(const char *path, char *buffer, size_t size);

/**
 * @brief Get the current working directory
 * @param buffer output buffer
 * @param size buffer size
 * @return pointer to buffer if success, NULL if failure
 */
char *get_cwd(char *buffer, size_t size);

/**
 * @brief Get the file separator character
 */
char get_path_separator();

/**
 * @brief Create a directory recursively
 * @param path directory path
 * @return 0 on success, -1 on failure
 */
int create_directory(const char *path);

/**
 * @brief Get environment variable (cross-platform)
 */
char *getenv_safe(const char *name, char *buffer, size_t size);

/**
 * @brief Get the real user home directory
 * @return allocated string (must be freed) or NULL
 */
char *get_home_dir();

/**
 * @brief Get the base directory of the executable
 * @param buffer output buffer
 * @param size buffer size
 * @return pointer to buffer if success, NULL if failure
 */
char *get_exe_dir(char *buffer, size_t size);

/**
 * @brief Get the platform-specific redteam config directory
 * @param buffer output buffer
 * @param size buffer size
 * @return pointer to buffer if success, NULL if failure
 */
char *get_config_dir(char *buffer, size_t size);

/**
 * @brief Get operating system name
 * @return string constant
 */
const char *get_os_name();

/**
 * @brief Get operating system architecture
 * @return string constant (e.g., "x86_64", "arm64")
 */
const char *get_os_arch();

/**
 * @brief Sleep for specified milliseconds
 */
void ms_sleep(unsigned int ms);

/**
 * @brief Get system uptime
 * @return uptime in seconds
 */
unsigned long get_system_uptime();

#endif // REDTEAM_PLATFORM_H
