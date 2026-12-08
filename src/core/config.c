#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <yaml.h>
#include <json-c/json.h>

// Вспомогательные функции
static char* read_file_content(const char* path) {
    FILE* file = fopen(path, "r");
    if (file == NULL) {
        return NULL;
    }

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

// Конфигурация по умолчанию
static void config_apply_defaults(rt_config_t* config) {
    strcpy(config->general_language, "ru");

    // Profiles
    config->profiles.arm_mini_resource_usage = strdup("low");
    config->profiles.arm_mini_parallel_threads = 2;
    config->profiles.arm_full_resource_usage = strdup("high");
    config->profiles.arm_full_parallel_threads = 4;

    // Network scope
    config->network_scope.target_count = 0;
    config->network_scope.exclude_count = 0;

    // Egress control
    config->egress_control.egress_guard_mode = RT_PERM_ALLOWED;
    config->egress_control.dns_count = 0;
    config->egress_control.port_count = 0;
    config->egress_control.tor_allowed = 0;
    config->egress_control.local_net_count = 0;
}

// Создать конфигурацию по умолчанию
rt_config_t* config_default_create() {
    rt_config_t* config = calloc(1, sizeof(rt_config_t));
    if (config == NULL) {
        return NULL;
    }

    config_apply_defaults(config);
    return config;
}

// Выделение памяти для строковых массивов
static void free_string_array(char** arr, int count) {
    if (arr == NULL) return;
    for (int i = 0; i < count; i++) {
        if (arr[i] != NULL) {
            free(arr[i]);
            arr[i] = NULL;
        }
    }
}

// Уничтожить конфигурацию
void config_destroy(rt_config_t* config) {
    if (config == NULL) return;

    // Освобождаем профили
    if (config->profiles.arm_mini_resource_usage) {
        free(config->profiles.arm_mini_resource_usage);
    }
    if (config->profiles.arm_full_resource_usage) {
        free(config->profiles.arm_full_resource_usage);
    }

    // Освобождаем сеть
    free_string_array(config->network_scope.target_networks, config->network_scope.target_count);
    free_string_array(config->network_scope.exclude_subnets, config->network_scope.exclude_count);

    // Освобождаем_egress
    free_string_array(config->egress_control.dns_allowed, config->egress_control.dns_count);

    free(config);
}

// Загрузка из файла YAML
rt_config_t* config_load(const char* path) {
    // Пробуем загрузить файл
    char* content = read_file_content(path);
    if (content == NULL) {
        fprintf(stderr, "Конфигурация не найдена: %s, используется профиль по умолчанию\n", path);
        return config_default_create();
    }

    rt_config_t* config = calloc(1, sizeof(rt_config_t));
    if (config == NULL) {
        free(content);
        return NULL;
    }

    config_apply_defaults(config);

    // Парсим YAML
    // TODO: Реализовать полноценный парсер YAML
    // Для простоты пока считаем, что базовая конфигурация валидна
    config_validate(config);

    free(content);
    return config;
}

// Валидация конфигурации
int config_validate(rt_config_t* config) {
    if (config == NULL) return -1;

    // Проверка значений по умолчанию
    if (strcmp(config->profiles.arm_mini_resource_usage, "low") == 0 ||
        strcmp(config->profiles.arm_mini_resource_usage, "high") == 0) {
        // OK
    } else {
        // WARNING
    }

    if (config->profiles.arm_mini_parallel_threads < 1 || 
        config->profiles.arm_mini_parallel_threads > 16) {
        config->profiles.arm_mini_parallel_threads = 2;
    }

    return 0;
}

// Проверка, находится ли цель в scope
int config_is_in_scope(const rt_config_t* config, const char* target) {
    if (config == NULL || target == NULL) return -1;

    if (config->network_scope.target_count == 0) {
        return 1; // Все цели разрешены, если нет заданных сетей
    }

    // Простая проверка: совпадает ли с одной из сетей
    for (int i = 0; i < config->network_scope.target_count; i++) {
        if (strstr(target, config->network_scope.target_networks[i]) != NULL) {
            return 1;
        }
    }

    return 0;
}

// Проверка черного списка
int config_target_is_blacklisted(const rt_config_t* config, const char* target) {
    if (config == NULL || target == NULL) return -1;

    // TODO: Проверка по out_of_scope.yaml
    return 0;
}

// Проверка egress
int config_egress_is_allowed(const rt_config_t* config, const char* dns) {
    if (config == NULL || dns == NULL) return -1;

    // Простая проверка по DNS whitelist
    for (int i = 0; i < config->egress_control.dns_count; i++) {
        if (strstr(dns, config->egress_control.dns_allowed[i]) != NULL) {
            return 1;
        }
    }

    return 0;
}

// Проверка запрещенного порта
int config_port_is_forbidden(const rt_config_t* config, int port) {
    if (config == NULL) return -1;

    for (int i = 0; i < config->egress_control.port_count; i++) {
        if (config->egress_control.forbidden_ports[i] == port) {
            return -1;
        }
    }

    return 0;
}
