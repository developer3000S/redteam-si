#ifndef REDTEAM_PLATFORM_H
#define REDTEAM_PLATFORM_H

// Кроссплатформенные функции
int rt_platform_get_os_type(); // RT_OS_LINUX, RT_OS_MACOS, RT_OS_WINDOWS
char* rt_platform_get_user_home();
int rt_platform_mkdir(const char* path);
int rt_platform_copy_file(const char* src, const char* dst);
int rt_platform_is_symlink_supported();

#endif // REDTEAM_PLATFORM_H
