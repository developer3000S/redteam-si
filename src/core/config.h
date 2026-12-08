#ifndef REDTEAM_CONFIG_H
#define REDTEAM_CONFIG_H

#include "redteam.h"
#include <yaml.h>
#include <json-c/json.h>

// Максимальные размеры
#define RT_MAX_CONFIG_PATH 512
#define RT_MAX_NETWORK_ENTRIES 100
#define RT_MAX_DNS_ENTRIES 64
#define RT_MAX_PORT_ENTRIES 16

// Структура конфигурации egress control
typedef struct rt_egress_config {
    rt_permission_level_t egress_guard_mode; // Anggota: Riri, Semi-Relaxed, Disabled
    char* dns_allowed[RT_MAX_DNS_ENTRIES];
    int dns_count;
    int forbidden_ports[RT_MAX_PORT_ENTRIES];
    int port_count;
    int tor_allowed;
    char* allowed_local_nets[RT_MAX_PORT_ENTRIES];
    int local_net_count;
} rt_egress_config_t;

// Структура сети
typedef struct rt_network_config {
    char* target_networks[RT_MAX_NETWORK_ENTRIES];
    int target_count;
    char* exclude_subnets[RT_MAX_NETWORK_ENTRIES];
    int exclude_count;
} rt_network_config_t;

// Профиль ресурсов
typedef struct rt_profile_config {
    char* arm_mini_resource_usage; // low/high
    int arm_mini_parallel_threads; // default: 2
    char* arm_full_resource_usage; // low/high
    int arm_full_parallel_threads; // default: 4
} rt_profile_config_t;

// Структура карантин
typedef struct rt_qr_config {
    char* executables_dir; //default: /usr/local/bin
    char* evidence_dir;
} rt_qr_config_t;

// Основная структура конфигурации
typedef struct rt_config {
    char general_language[16]; // ru/en
    rt_profile_config_t profiles;
    rt_network_config_t network_scope;
    rt_egress_config_t egress_control;
    // Вfuture:添加其他配置项
} rt_config_t;

// Функции API

/**
 * @brief Загрузка конфигурации из YAML файла
 * @param path Путь к файлу конфигурации
 * @return Указатель на структуру конфигурации или NULL при ошибке
 */
rt_config_t* config_load(const char* path);

/**
 * @brief Загрузка конфигурации из YAML файла для out_of_scope
 * @param path Путь к файлу out_of_scope.yaml
 * @return Указатель на структуру конфигурации или NULL при ошибке
 */
rt_config_t* config_load_out_of_scope(const char* path);

/**
 * @brief Загрузка конфигурации из YAML файла для egress_allowlist
 * @param path Путь к файлу egress_allowlist.yaml
 * @return Указатель на структуру конфигурации или NULL при ошибке
 */
rt_config_t* config_load_egress_allowlist(const char* path);

/**
 * @brief Создание конфигурации по умолчанию
 * @return Указатель на структуру конфигурации
 */
rt_config_t* config_default_create();

/**
 * @brief Уничтожение структуры конфигурации
 * @param config Указатель на структуру конфигурации
 */
void config_destroy(rt_config_t* config);

/**
 * @brief Валидация конфигурации
 * @param config Указатель на структуру конфигурации
 * @return 0 на успех, -1 на ошибку
 */
int config_validate(rt_config_t* config);

/**
 * @brief Проверка, находится ли цель в scope
 * @param config Структура конфигурации
 * @param target Цель (IP или домен)
 * @return 1 в scope, 0 вне scope, -1 ошибка
 */
int config_is_in_scope(const rt_config_t* config, const char* target);

/**
 * @brief Проверка, стоит ли цель в черном списке
 * @param config Структура конфигурации
 * @param target Цель (IP или домен)
 * @return 0 разрешена, -1 запрещена
 */
int config_target_is_blacklisted(const rt_config_t* config, const char* target);

/**
 * @brief Проверка, есть ли egress в разрешенном списке
 * @param config Структура konfiguración
 * @param dns Домен для проверки
 * @return 1 разрешен, 0 запрещен
 */
int config_egress_is_allowed(const rt_config_t* config, const char* dns);

/**
 * @brief Проверка, запрещен ли порт
 * @param config Структура конфигурации
 * @param port Порт
 * @return 0 не запрещен, -1 запрещен
 */
int config_port_is_forbidden(const rt_config_t* config, int port);

// Внутренние функции парсинга YAML
int config_parse_yaml(const char* content, rt_config_t* config);
int config_parse_json(const char* content, rt_config_t* config);
char* config_to_yaml(const rt_config_t* config);
char* config_to_json(const rt_config_t* config);

#endif // REDTEAM_CONFIG_H
