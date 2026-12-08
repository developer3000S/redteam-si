#define _GNU_SOURCE
#include "utils.h"
#include <openssl/md5.h>
#include <openssl/sha.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>
#include <netdb.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include <libgen.h>
#include <errno.h>

// Валидация IP-адреса (IPv4)
int rt_is_valid_ip(const char* ip) {
    if (ip == NULL) return 0;
    struct sockaddr_in sa;
    return inet_pton(AF_INET, ip, &(sa.sin_addr)) > 0;
}

// Валидация CIDR (например, 192.168.1.0/24)
int rt_is_valid_cidr(const char* cidr) {
    if (cidr == NULL) return 0;
    char ip[64];
    int prefix_len;
    int result = sscanf(cidr, "%63[^/]/%d", ip, &prefix_len);
    if (result != 2) return 0;
    if (prefix_len < 0 || prefix_len > 32) return 0;
    return rt_is_valid_ip(ip);
}

// Проверка, находится ли IP в CIDR сети
int rt_ip_in_cidr(const char* ip, const char* cidr) {
    if (ip == NULL || cidr == NULL) return 0;
    char cidr_ip[64];
    int prefix_len;
    int result = sscanf(cidr, "%63[^/]/%d", cidr_ip, &prefix_len);
    if (result != 2) return 0;

    uint32_t ip_addr, cidr_addr, mask;
    inet_pton(AF_INET, ip, &ip_addr);
    inet_pton(AF_INET, cidr_ip, &cidr_addr);
    mask = (prefix_len == 0) ? 0 : ~((1ULL << (32 - prefix_len)) - 1);
    return (ip_addr & mask) == (cidr_addr & mask);
}

// Преобразование sockaddr в строку IP
char* rt_ip_ntoa(struct sockaddr* addr, char* buf, size_t len) {
    if (addr == NULL || buf == NULL || len == 0) return NULL;
    switch (addr->sa_family) {
        case AF_INET:
            return (char *)inet_ntop(AF_INET, &(((struct sockaddr_in*)addr)->sin_addr), buf, len);
        case AF_INET6:
            return (char *)inet_ntop(AF_INET6, &(((struct sockaddr_in6*)addr)->sin6_addr), buf, len);
        default:
            return NULL;
    }
}

// Вычисление MD5 хеша
char* rt_compute_md5(const unsigned char* data, size_t len) {
    static char hex[33];
    unsigned char hash[MD5_DIGEST_LENGTH];
    MD5(data, len, hash);
    for (int i = 0; i < MD5_DIGEST_LENGTH; i++) {
        sprintf(hex + (i * 2), "%02x", hash[i]);
    }
    return hex;
}

// Вычисление SHA256 хеша
char* rt_compute_sha256(const unsigned char* data, size_t len) {
    static char hex[65];
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(data, len, hash);
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(hex + (i * 2), "%02x", hash[i]);
    }
    return hex;
}

// Вычисление простой контрольной суммы
uint32_t rt_compute_checksum(const unsigned char* data, size_t len) {
    uint32_t sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum = (sum << 1) + data[i];
    }
    return sum;
}

// Проверка существования файла
int rt_file_exists(const char* path) {
    if (path == NULL) return 0;
    struct stat buffer;
    return (stat(path, &buffer) == 0);
}

// Проверка доступности файла для чтения
int rt_file_readable(const char* path) {
    if (path == NULL) return 0;
    return access(path, R_OK) == 0;
}

// Проверка доступности файла для записи
int rt_file_writable(const char* path) {
    if (path == NULL) return 0;
    // Проверяем доступность директории
    char* path_copy = strdup(path);
    if (path_copy == NULL) return 0;
    char* dir = dirname(path_copy);
    int writable = access(dir, W_OK) == 0;
    free(path_copy);
    return writable;
}

// Создание директории
int rt_create_directory(const char* path, mode_t mode) {
    if (path == NULL) return -1;
    // Проверка на существование
    struct stat buffer;
    if (stat(path, &buffer) == 0) {
        return S_ISDIR(buffer.st_mode) ? 0 : -1; // Уже существует и это директория
    }
    return mkdir(path, mode);
}

// Удаление файла
int rt_delete_file(const char* path) {
    if (path == NULL) return -1;
    return remove(path);
}

// Копирование файла
int rt_copy_file(const char* src, const char* dst) {
    if (src == NULL || dst == NULL) return -1;
    FILE* source = fopen(src, "rb");
    if (source == NULL) return -1;
    FILE* dest = fopen(dst, "wb");
    if (dest == NULL) {
        fclose(source);
        return -1;
    }
    char buffer[4096];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        fwrite(buffer, 1, bytes, dest);
    }
    fclose(source);
    fclose(dest);
    return 0;
}

// Перемещение файла
int rt_move_file(const char* src, const char* dst) {
    if (src == NULL || dst == NULL) return -1;
    return rename(src, dst);
}

// Чтение файла в строку
char* rt_read_file_text(const char* path) {
    FILE* file = fopen(path, "r");
    if (file == NULL) return NULL;
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    char* content = malloc(size + 1);
    if (content == NULL) {
        fclose(file);
        return NULL;
    }
    fread(content, 1, size, file);
    content[size] = '\0';
    fclose(file);
    return content;
}

// Запись строки в файл
int rt_write_file_text(const char* path, const char* content) {
    if (path == NULL || content == NULL) return -1;
    FILE* file = fopen(path, "w");
    if (file == NULL) return -1;
    fwrite(content, strlen(content), 1, file);
    fclose(file);
    return 0;
}

// Добавление строки в файл
int rt_append_file_text(const char* path, const char* content) {
    if (path == NULL || content == NULL) return -1;
    FILE* file = fopen(path, "a");
    if (file == NULL) return -1;
    fwrite(content, strlen(content), 1, file);
    fclose(file);
    return 0;
}

// Получение списка файлов в директории
int rt_list_directory(const char* path, char** entries, int max_entries) {
    if (path == NULL || entries == NULL || max_entries <= 0) return 0;
    DIR* dir = opendir(path);
    if (dir == NULL) return -1;
    struct dirent* entry;
    int count = 0;
    while ((entry = readdir(dir)) != NULL && count < max_entries) {
        if (entry->d_name[0] == '.') continue; // Пропуск . и ..
        strncpy(entries[count], entry->d_name, 256);
        entries[count][255] = '\0';
        count++;
    }
    closedir(dir);
    return count;
}

// Получение размера файла
int rt_get_file_size(const char* path, size_t* size) {
    if (path == NULL || size == NULL) return -1;
    struct stat buffer;
    if (stat(path, &buffer) != 0) return -1;
    *size = buffer.st_size;
    return 0;
}

// Проверка открытости порта
int rt_is_port_open(const char* host, int port, int timeout_ms) {
    if (host == NULL) return -1;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) return -1;
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);
    fcntl(sockfd, F_SETFL, O_NONBLOCK);
    int ret = connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (ret == 0) {
        close(sockfd);
        return 1; // Порт открыт
    }
    if (errno != EINPROGRESS) {
        close(sockfd);
        return 0; // Порт закрыт или ошибка
    }
    // Ждем с таймаутом
    fd_set readfds, excfds;
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    FD_SET(sockfd, &readfds);
    FD_SET(sockfd, &excfds);
    int result = select(sockfd + 1, &readfds, NULL, &excfds, &tv);
    if (result <= 0) {
        close(sockfd);
        return 0; // Таймаут
    }
    close(sockfd);
    return 1;
}

// Получение IP адреса интерфейса
int rt_get_interface_ip(const char* iface, char* ip, size_t len) {
    if (iface == NULL || ip == NULL || len == 0) return -1;
    int fd;
    struct ifreq ifr;
    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) return -1;
    strncpy(ifr.ifr_name, iface, IFNAMSIZ - 1);
    if (ioctl(fd, SIOCGIFADDR, &ifr) < 0) {
        close(fd);
        return -1;
    }
    struct sockaddr_in* addr = (struct sockaddr_in*)&ifr.ifr_addr;
    inet_ntop(AF_INET, &addr->sin_addr, ip, len);
    close(fd);
    return 0;
}

// Получение доменного имени по IP
char* rt_get_host_by_ip(const char* ip) {
    if (ip == NULL) return NULL;
    struct hostent* he = gethostbyaddr(ip, strlen(ip), AF_INET);
    if (he == NULL) return NULL;
    return strdup(he->h_name);
}

// Получение локального IP
int rt_get_local_ip(char* ip, size_t len) {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) return -1;
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(53); // Ping DNS сервер
    inet_pton(AF_INET, "8.8.8.8", &server_addr.sin_addr);
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        close(sockfd);
        return -1;
    }
    struct sockaddr_in local_addr;
    socklen_t addrlen = sizeof(local_addr);
    if (getsockname(sockfd, (struct sockaddr*)&local_addr, &addrlen) < 0) {
        close(sockfd);
        return -1;
    }
    inet_ntop(AF_INET, &local_addr.sin_addr, ip, len);
    close(sockfd);
    return 0;
}

// Получение текущей временной метки в строке
char* rt_get_timestamp_str() {
    static char buffer[64];
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y%m%d_%H%M%S", tm_info);
    return buffer;
}

// Вычисление разницы между временными метками (в секундах)
int rt_get_time_diff_seconds(time_t t1, time_t t2) {
    return (int)(t2 - t1);
}

// Задержка в миллисекундах
int rt_wait_ms(int ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    nanosleep(&ts, NULL);
    return 0;
}

// Генерация случайного 32-битного числа
uint32_t rt_random_u32() {
    uint32_t random = 0;
    FILE* f = fopen("/dev/urandom", "rb");
    if (f != NULL) {
        fread(&random, sizeof(random), 1, f);
        fclose(f);
    } else {
        random = rand();
    }
    return random;
}

// Генерация случайного 64-битного числа
uint64_t rt_random_u64() {
    uint64_t random = 0;
    FILE* f = fopen("/dev/urandom", "rb");
    if (f != NULL) {
        fread(&random, sizeof(random), 1, f);
        fclose(f);
    } else {
        random = ((uint64_t)rand() << 32) | rand();
    }
    return random;
}

// Генерация UUID
char* rt_generate_uuid() {
    static char uuid[37];
    uint32_t a = rt_random_u32();
    uint32_t b = rt_random_u32();
    uint32_t c = rt_random_u32();
    uint32_t d = rt_random_u32();
    snprintf(uuid, sizeof(uuid), "%08x-%04x-%04x-%04x-%08x%08x",
             a & 0xFFFFFFFF,
             (b >> 16) & 0xFFFF,
             b & 0xFFFF,
             (c >> 16) & 0xFFFF,
             c & 0xFFFF,
             d & 0xFFFFFFFF);
    return uuid;
}

// Генерация ID сессии
char* rt_generate_session_id(const char* prefix) {
    static char session_id[128];
    char timestamp[32];
    rt_get_timestamp_str();
    snprintf(timestamp, sizeof(timestamp), "%ld", (long)time(NULL));
    snprintf(session_id, sizeof(session_id), "%s_%s_%s", prefix, timestamp, rt_generate_uuid());
    return session_id;
}

// Обрезка строки (удаляет пробелы по краям)
char* rt_string_trim(char* str) {
    if (str == NULL) return NULL;
    // Удаление ведущих пробелов
    char* start = str;
    while (isspace(*start)) start++;
    if (*start == '\0') {
        // Все пробелы - делаем пустой строкой
        str[0] = '\0';
        return str;
    }
    // Удаление хвостовых пробелов
    char* end = start + strlen(start) - 1;
    while (end > start && isspace(*end)) end--;
    *(end + 1) = '\0';
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
    return str;
}

// Проверка Подстрока
int rt_string_contains(const char* str, const char* substr) {
    if (str == NULL || substr == NULL) return 0;
    return strstr(str, substr) != NULL;
}

// Сравнение строк
int rt_string_equals(const char* str1, const char* str2) {
    if (str1 == NULL || str2 == NULL) return 0;
    return strcmp(str1, str2) == 0;
}

// Перевод в нижний регистр
char* rt_string_to_lowercase(char* str) {
    if (str == NULL) return NULL;
    for (char* p = str; *p != '\0'; p++) {
        *p = tolower(*p);
    }
    return str;
}

// Проверка наличия элемента в массиве
int rt_array_contains(const char** arr, int count, const char* val) {
    if (arr == NULL || val == NULL) return 0;
    for (int i = 0; i < count; i++) {
        if (arr[i] != NULL && strcmp(arr[i], val) == 0) {
            return 1;
        }
    }
    return 0;
}

// Добавление элемента в массив
int rt_array_add(char** arr, int* count, int* capacity, const char* val) {
    if (arr == NULL || count == NULL || capacity == NULL || val == NULL) return -1;
    if (*count >= *capacity) {
        *capacity = *capacity == 0 ? 16 : *capacity * 2;
        char** new_arr = realloc(arr, *capacity * sizeof(char*));
        if (new_arr == NULL) return -1;
        arr = new_arr;
    }
    arr[(*count)++] = strdup(val);
    return 0;
}

// Очистка массива
void rt_array_clear(char** arr, int* count) {
    if (arr == NULL || count == NULL) return;
    for (int i = 0; i < *count; i++) {
        if (arr[i] != NULL) {
            free(arr[i]);
            arr[i] = NULL;
        }
    }
    *count = 0;
}
