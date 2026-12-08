#include "platform.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <sys/stat.h>

int rt_platform_get_os_type() {
#if defined(__linux__)
    return 1;
#elif defined(__APPLE__)
    return 2;
#elif defined(_WIN32)
    return 3;
#else
    return 0;
#endif
}

char* rt_platform_get_user_home() {
    char* home = getenv("HOME");
    if (home != NULL) {
        static char buffer[PATH_MAX];
        strncpy(buffer, home, sizeof(buffer));
        return buffer;
    }
    return NULL;
}

int rt_platform_mkdir(const char* path) {
    return mkdir(path, 0755);
}

int rt_platform_copy_file(const char* src, const char* dst) {
    FILE* s = fopen(src, "rb");
    if (!s) return -1;
    FILE* d = fopen(dst, "wb");
    if (!d) { fclose(s); return -1; }
    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), s)) > 0) {
        fwrite(buf, 1, n, d);
    }
    fclose(s);
    fclose(d);
    return 0;
}

int rt_platform_is_symlink_supported() {
    return 1; // Linux и macOS поддерживают symlink
}
