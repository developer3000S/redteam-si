#ifndef REDTEAM_UTILS_H
#define REDTEAM_UTILS_H

#include "redteam.h"
#include <stdint.h>

// Валидация и парсинг IP-адресов
extern int rt_is_valid_ip(const char* ip);
extern int rt_is_valid_cidr(const char* cidr);
extern int rt_ip_in_cidr(const char* ip, const char* cidr);
extern char* rt_ip_ntoa(struct sockaddr* addr, char* buf, size_t len);

// Вычисление контрольных сумм
extern char* rt_compute_md5(const unsigned char* data, size_t len);
extern char* rt_compute_sha256(const unsigned char* data, size_t len);
extern uint32_t rt_compute_checksum(const unsigned char* data, size_t len);

// Работа с файлами
extern int rt_file_exists(const char* path);
extern int rt_file_readable(const char* path);
extern int rt_file_writable(const char* path);
extern int rt_create_directory(const char* path, mode_t mode);
extern int rt_delete_file(const char* path);
extern int rt_copy_file(const char* src, const char* dst);
extern int rt_move_file(const char* src, const char* dst);
extern char* rt_read_file_text(const char* path);
extern int rt_write_file_text(const char* path, const char* content);
extern int rt_append_file_text(const char* path, const char* content);
extern int rt_list_directory(const char* path, char** entries, int max_entries);
extern int rt_get_file_size(const char* path, size_t* size);

// Сетевые утилиты
extern int rt_is_port_open(const char* host, int port, int timeout_ms);
extern int rt_get_interface_ip(const char* iface, char* ip, size_t len);
extern char* rt_get_host_by_ip(const char* ip);
extern int rt_get_local_ip(char* ip, size_t len);

// Временные утилиты
extern char* rt_get_timestamp_str();
extern int rt_get_time_diff_seconds(time_t t1, time_t t2);
extern int rt_wait_ms(int ms);

// Случайные числа и ID
extern uint32_t rt_random_u32();
extern uint64_t rt_random_u64();
extern char* rt_generate_uuid();
extern char* rt_generate_session_id(const char* prefix);

// Утилиты строк
extern char* rt_string_trim(char* str);
extern int rt_string_contains(const char* str, const char* substr);
extern int rt_string_equals(const char* str1, const char* str2);
extern char* rt_string_to_lowercase(char* str);

// Утилиты массивов
extern int rt_array_contains(const char** arr, int count, const char* val);
extern int rt_array_add(char** arr, int* count, int* capacity, const char* val);
extern void rt_array_clear(char** arr, int* count);

// VCAN-соответствие (для audit logs)
typedef struct rt_vcan_record {
    char id[64];
    char timestamp[64];
    char operator[64];
    char target[256];
    char evidence_path[512];
    char status[32];
} rt_vcan_record_t;

// Импорты системных библиотек для шифрования и сетевых операций
#ifdef __linux__
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <sys/ioctl.h>
#endif

#ifdef __APPLE__
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <sys/ioctl.h>
#endif

#endif // REDTEAM_UTILS_H
