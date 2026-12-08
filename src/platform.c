/**
 * @file platform.c
 * @brief Cross-platform abstraction layer implementation
 */

#include "platform.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef WIN32
    #define _CRT_SECURE_NO_WARNINGS
    #include <direct.h>
    #include <io.h>
#else
    #include <unistd.h>
    #include <sys/ioctl.h>
#endif

int execute_command(const char *cmd, char *output, size_t output_size) {
    if (!cmd || !output || output_size == 0) {
        LOG_ERROR("execute_command: invalid parameters");
        return -1;
    }

    FILE *fp = popen(cmd, "r");
    if (!fp) {
        LOG_ERROR("popen failed: errno=%d", errno);
        return -1;
    }

    size_t total = 0;
    while (total < output_size - 1) {
        size_t read_size = fread(output + total, 1, output_size - total - 1, fp);
        if (read_size == 0) break;
        total += read_size;
    }
    output[total] = '\0';

    int status = pclose(fp);
    if (status == -1) {
        LOG_ERROR("pclose failed");
        return -1;
    }

    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

int spawn_process(char **argv, process_id_t *pid) {
    if (!argv || !pid) {
        LOG_ERROR("spawn_process: invalid parameters");
        return -1;
    }

#ifdef WIN32
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);

    if (!CreateProcessA(NULL, argv[0], NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        LOG_ERROR("CreateProcess failed: error=%d", GetLastError());
        return -1;
    }

    *pid = (process_id_t)pi.hProcess;
    CloseHandle(pi.hThread);
    return 0;
#else
    *pid = fork();
    if (*pid < 0) {
        LOG_ERROR("fork failed: errno=%d", errno);
        return -1;
    }

    if (*pid == 0) {
        // Child process
        execvp(argv[0], argv);
        _exit(127);  // Exit if exec fails
    }

    return 0;
#endif
}

int wait_for_process(process_id_t pid, int timeout) {
    if (pid <= 0) return -1;

#ifdef WIN32
    HANDLE hProcess = (HANDLE)pid;
    DWORD wait_result = WaitForSingleObject(hProcess, timeout);
    if (wait_result == WAIT_OBJECT_0) {
        DWORD exit_code;
        GetExitCodeProcess(hProcess, &exit_code);
        CloseHandle(hProcess);
        return (int)exit_code;
    } else if (wait_result == WAIT_TIMEOUT) {
        return -2;  // Timeout
    }
    return -1;
#else
    int status;
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    // For timeout support, we'd need a more complex implementation
    if (timeout > 0) {
        // Simple poll loop for timeout
        struct timeval tv;
        tv.tv_sec = timeout / 1000;
        tv.tv_usec = (timeout % 1000) * 1000;
        
        int retval = select(0, NULL, NULL, NULL, &tv);
        if (retval > 0) {
            // Timeout - can't check child status easily
            return -2;
        }
    }

    if (waitpid(pid, &status, 0) < 0) {
        LOG_ERROR("waitpid failed: errno=%d", errno);
        return -1;
    }

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    return -1;
#endif
}

int kill_process(process_id_t pid) {
    if (pid <= 0) return -1;

#ifdef WIN32
    HANDLE hProcess = (HANDLE)pid;
    if (!TerminateProcess(hProcess, 1)) {
        LOG_ERROR("TerminateProcess failed: error=%d", GetLastError());
        return -1;
    }
    CloseHandle(hProcess);
    return 0;
#else
    if (kill(pid, SIGTERM) == 0) {
        return 0;
    }
    if (kill(pid, SIGKILL) == 0) {
        return 0;
    }
    LOG_ERROR("kill failed: errno=%d", errno);
    return -1;
#endif
}

int file_exists(const char *path) {
    if (!path) return 0;

#ifdef WIN32
    struct _stat64 buffer;
    return (_stat64(path, &buffer) == 0 && !(buffer.st_mode & _S_IFDIR));
#else
    struct stat buffer;
    return (stat(path, &buffer) == 0 && S_ISREG(buffer.st_mode));
#endif
}

char *get_absolute_path(const char *path, char *buffer, size_t size) {
    if (!path || !buffer || size == 0) return NULL;

#ifdef WIN32
    if (_fullpath(buffer, path, size) == NULL) {
        LOG_ERROR("_fullpath failed");
        return NULL;
    }
#else
    if (realpath(path, buffer) == NULL) {
        LOG_ERROR("realpath failed: errno=%d", errno);
        return NULL;
    }
#endif
    return buffer;
}

char *get_cwd(char *buffer, size_t size) {
    if (!buffer || size == 0) return NULL;

#ifdef WIN32
    if (_getcwd(buffer, size) == NULL) {
        LOG_ERROR("_getcwd failed");
        return NULL;
    }
#else
    if (getcwd(buffer, size) == NULL) {
        LOG_ERROR("getcwd failed: errno=%d", errno);
        return NULL;
    }
#endif
    return buffer;
}

char get_path_separator() {
#ifdef WIN32
    return '\\';
#else
    return '/';
#endif
}

int create_directory(const char *path) {
    if (!path) return -1;

#ifdef WIN32
    return _mkdir(path);
#else
    return mkdir(path, 0755);
#endif
}

char *getenv_safe(const char *name, char *buffer, size_t size) {
    if (!name || !buffer || size == 0) return NULL;

#ifdef WIN32
    size_t out_size = 0;
    getenv_s(&out_size, buffer, size, name);
#else
    char *env = getenv(name);
    if (!env) return NULL;
    strncpy(buffer, env, size);
    buffer[size - 1] = '\0';
#endif
    return buffer;
}

char *get_home_dir() {
    char *home = NULL;
#ifdef WIN32
    size_t size = 0;
    getenv_s(&size, NULL, 0, "HOME");
    if (size == 0) {
        size = 260;  // MAX_PATH
        home = safe_malloc(size + 1);
        _get_environment_variable(home, size, "USERPROFILE");
    } else {
        home = safe_malloc(size + 1);
        getenv_s(&size, home, size, "HOME");
    }
    return home;
#else
    home = safe_strdup(getenv("HOME"));
    if (!home) home = safe_strdup(getenv("USERPROFILE"));
    return home;
#endif
}

char *get_exe_dir(char *buffer, size_t size) {
    if (!buffer || size == 0) return NULL;

#ifdef WIN32
    DWORD len = GetModuleFileNameA(NULL, buffer, size);
    if (len == 0 || len == size) return NULL;
    buffer[len] = '\0';
    char *last_slash = strrchr(buffer, '\\');
    if (last_slash) *last_slash = '\0';
    return buffer;
#else
    ssize_t len = readlink("/proc/self/exe", buffer, size - 1);
    if (len == -1) {
        // Fallback: use cwd
        return get_cwd(buffer, size);
    }
    buffer[len] = '\0';
    char *last_slash = strrchr(buffer, '/');
    if (last_slash) *last_slash = '\0';
    return buffer;
#endif
}

char *get_config_dir(char *buffer, size_t size) {
    if (!buffer || size == 0) return NULL;

    char *param;
    param = getenv_safe("XDG_CONFIG_HOME", buffer, size);
    if (param) {
        strcat(buffer, "/redteam");
        return buffer;
    }

    char *home = get_home_dir();
    if (!home) return NULL;
    snprintf(buffer, size, "%s/.redteam", home);
    free(home);
    return buffer;
}

const char *get_os_name() {
#ifdef WIN32
    return "Windows";
#elif defined(__APPLE__) && defined(__MACH__)
    return "macOS";
#elif defined(__linux__)
    return "Linux";
#elif defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
    return "BSD";
#else
    return "Unknown";
#endif
}

const char *get_os_arch() {
#ifdef _M_X64
    return "x86_64";
#elif defined(_M_IX86)
    return "x86";
#elif defined(_M_ARM64)
    return "arm64";
#elif defined(__x86_64__)
    return "x86_64";
#elif defined(__i386__)
    return "x86";
#elif defined(__aarch64__)
    return "arm64";
#elif defined(__arm__)
    return "arm";
#else
    return "unknown";
#endif
}

void ms_sleep(unsigned int ms) {
#ifdef WIN32
    Sleep(ms);
#else
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#endif
}

unsigned long get_system_uptime() {
#ifdef WIN32
    return GetTickCount64() / 1000;
#else
    struct sysinfo info;
    sysinfo(&info);
    return (unsigned long)info.uptime;
#endif
}
