/**
 * @file config.c
 * @brief Configuration management implementation
 */

#include "config.h"
#include "utils.h"
#include "platform.h"
#include "yaml.h"  // libyaml
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <json-c/json.h>  // json-c

// Initialize config with defaults
void config_init(RedTeamConfig *config) {
    if (!config) return;
    
    memset(config, 0, sizeof(RedTeamConfig));
    
    strcpy(config->version, "1.0.0");
    strcpy(config->general_language, "RU");
    strcpy(config->log_level, "info");
    strcpy(config->egress_control.egress_guard_mode, "strict");
    
    // Set default profiles
    Profile profiles[] = {
        {"arm_mini", 0, 2, 1},
        {"arm_full", 1, 4, 2},
        {"standard", 1, 4, 1}
    };
    config->profile_count = sizeof(profiles) / sizeof(profiles[0]);
    memcpy(config->profiles, profiles, sizeof(profiles));
    
    config->orchestrator.enabled = 0;
    config->orchestrator.name[0] = '\0';
    
    config->egress_control.enabled = 1;
    
    config->debug_mode = 0;
    
    // Set base directory
    get_cwd(config->base_dir, sizeof(config->base_dir));
}

// Load YAML configuration
int config_load(RedTeamConfig *config, const char *config_path) {
    if (!config) return -1;
    
    FILE *fp = fopen(config_path, "r");
    if (!fp) {
        LOG_ERROR("Cannot open config file: %s", config_path);
        return -1;
    }
    
    yaml_parser_t parser;
    if (!yaml_parser_initialize(&parser)) {
        fclose(fp);
        LOG_ERROR("Failed to initialize YAML parser");
        return -1;
    }
    
    yaml_parser_set_input_file(&parser, fp);
    
    config_init(config);  // Load with defaults first
    
    yaml_event_t event;
    yaml_event_type_t event_type;
    
    // Simple state machine for YAML parsing
    int in_scope = 0;
    int in_exclude = 0;
    int in_dns_whitelist = 0;
    
    while (yaml_parser_parse(&parser, &event)) {
        event_type = event.type;
        
        switch (event_type) {
            case YAML_SCALAR_EVENT:
                if (!in_scope && !in_exclude && !in_dns_whitelist) {
                    if (strcmp(event.data.scalar.value, "target_networks") == 0) {
                        in_scope = 1;
                    } else if (strcmp(event.data.scalar.value, "exclude_subnets") == 0) {
                        in_exclude = 1;
                    } else if (strcmp(event.data.scalar.value, "dns_lookup") == 0) {
                        in_dns_whitelist = 1;
                    }
                } else if (in_scope) {
                    config->network_scope.target_networks = 
                        realloc(config->network_scope.target_networks,
                               (config->network_scope.target_count + 1) * sizeof(char*));
                    config->network_scope.target_networks[config->network_scope.target_count++] = 
                        safe_strdup(event.data.scalar.value);
                } else if (in_exclude) {
                    config->network_scope.exclude_subnets = 
                        realloc(config->network_scope.exclude_subnets,
                               (config->network_scope.exclude_count + 1) * sizeof(char*));
                    config->network_scope.exclude_subnets[config->network_scope.exclude_count++] = 
                        safe_strdup(event.data.scalar.value);
                } else if (in_dns_whitelist) {
                    config->egress_control.dns_whitelist = 
                        realloc(config->egress_control.dns_whitelist,
                               (config->egress_control.dns_count + 1) * sizeof(char*));
                    config->egress_control.dns_whitelist[config->egress_control.dns_count++] = 
                        safe_strdup(event.data.scalar.value);
                }
                break;
                
            case YAML_MAPPING_END_EVENT:
                in_scope = 0;
                in_exclude = 0;
                in_dns_whitelist = 0;
                break;
                
            default:
                break;
        }
        
        yaml_event_delete(&event);
    }
    
    yaml_parser_delete(&parser);
    fclose(fp);
    
    return 0;
}

// Save configuration as YAML (simplified version)
int config_save(const RedTeamConfig *config, const char *config_path) {
    FILE *fp = fopen(config_path, "w");
    if (!fp) {
        LOG_ERROR("Cannot save config: %s", config_path);
        return -1;
    }
    
    fprintf(fp, "# RED TEAM PLATFORM Configuration\n");
    fprintf(fp, "version: %s\n", config->version);
    fprintf(fp, "general:\n");
    fprintf(fp, "  language: %s\n", config->general_language);
    fprintf(fp, "\n");
    
    // Profiles
    fprintf(fp, "profiles:\n");
    for (size_t i = 0; i < config->profile_count; i++) {
        fprintf(fp, "  %s:\n", config->profiles[i].name);
        fprintf(fp, "    resource_usage: %d\n", config->profiles[i].resource_usage);
        fprintf(fp, "    parallel_threads: %d\n", config->profiles[i].parallel_threads);
        fprintf(fp, "    timeout_multiplier: %d\n", config->profiles[i].timeout_multiplier);
    }
    
    // Network scope
    fprintf(fp, "\nnetwork_scope:\n");
    fprintf(fp, "  target_networks:\n");
    for (size_t i = 0; i < config->network_scope.target_count; i++) {
        fprintf(fp, "    - \"%s\"\n", config->network_scope.target_networks[i]);
    }
    fprintf(fp, "  exclude_subnets:\n");
    for (size_t i = 0; i < config->network_scope.exclude_count; i++) {
        fprintf(fp, "    - \"%s\"\n", config->network_scope.exclude_subnets[i]);
    }
    
    // Egress control
    fprintf(fp, "\negress_control:\n");
    fprintf(fp, "  enabled: %d\n", config->egress_control.enabled);
    fprintf(fp, "  egress_guard_mode: %s\n", config->egress_control.egress_guard_mode);
    fprintf(fp, "  dns_lookup:\n");
    for (size_t i = 0; i < config->egress_control.dns_count; i++) {
        fprintf(fp, "    - \"%s\"\n", config->egress_control.dns_whitelist[i]);
    }
    
    fclose(fp);
    return 0;
}

char *get_default_config_path(char *buffer, size_t size) {
    // Try config/ in current directory first
    get_cwd(buffer, size);
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '/') {
        buffer[len-1] = '\0';
    }
    strcat(buffer, "/config/config.yaml");
    return buffer;
}

void config_free(RedTeamConfig *config) {
    if (!config) return;
    
    for (size_t i = 0; i < config->network_scope.target_count; i++) {
        free(config->network_scope.target_networks[i]);
    }
    free(config->network_scope.target_networks);
    config->network_scope.target_networks = NULL;
    config->network_scope.target_count = 0;
    
    for (size_t i = 0; i < config->network_scope.exclude_count; i++) {
        free(config->network_scope.exclude_subnets[i]);
    }
    free(config->network_scope.exclude_subnets);
    config->network_scope.exclude_subnets = NULL;
    config->network_scope.exclude_count = 0;
    
    for (size_t i = 0; i < config->egress_control.dns_count; i++) {
        free(config->egress_control.dns_whitelist[i]);
    }
    free(config->egress_control.dns_whitelist);
    config->egress_control.dns_whitelist = NULL;
    config->egress_control.dns_count = 0;
}

int config_validate(const RedTeamConfig *config) {
    if (!config) return -1;
    
    // Check basic validations
    if (strlen(config->version) == 0) {
        LOG_WARN("Version is empty");
    }
    
    // Check if profiles exist
    if (config->profile_count == 0) {
        LOG_ERROR("No profiles configured");
        return -1;
    }
    
    // Check network scope
    if (config->network_scope.target_count == 0) {
        LOG_WARN("No target networks configured");
    }
    
    return 0;
}

Profile *get_profile_by_name(RedTeamConfig *config, const char *name) {
    if (!config || !name) return NULL;
    
    for (size_t i = 0; i < config->profile_count; i++) {
        if (strcmp(config->profiles[i].name, name) == 0) {
            return &config->profiles[i];
        }
    }
    return NULL;
}

Profile *get_active_profile(RedTeamConfig *config) {
    // Default to arm_mini for Raspberry Pi
    Profile *p = get_profile_by_name(config, "arm_mini");
    return p ? p : &config->profiles[0];
}

int set_active_profile(RedTeamConfig *config, const char *name) {
    Profile *p = get_profile_by_name(config, name);
    if (!p) return -1;
    // In a real implementation, we'd store active profile index
    // For now, we just return success
    return 0;
}

const char *config_get_string(const RedTeamConfig *config, const char *key) {
    if (!config || !key) return NULL;
    
    // Simple key-based lookup (simplified for prototype)
    if (strcmp(key, "version") == 0) return config->version;
    if (strcmp(key, "general_language") == 0) return config->general_language;
    if (strcmp(key, "log_level") == 0) return config->log_level;
    
    return NULL;
}

int config_get_int(const RedTeamConfig *config, const char *key, int default_value) {
    if (!config) return default_value;
    
    if (strcmp(key, "debug_mode") == 0) return config->debug_mode;
    if (strcmp(key, "resource_usage") == 0 && config->profile_count > 0) {
        return config->profiles[0].resource_usage;
    }
    
    return default_value;
}

int config_set_string(RedTeamConfig *config, const char *key, const char *value) {
    if (!config || !key || !value) return -1;
    
    if (strcmp(key, "version") == 0) {
        strncpy(config->version, value, sizeof(config->version) - 1);
        config->version[sizeof(config->version) - 1] = '\0';
        return 0;
    }
    // More set functions could be added...
    
    return -1;
}

int config_is_loaded(const RedTeamConfig *config) {
    return config != NULL;
}
