/**
 * @file config.h
 * @brief Configuration management for RED TEAM PLATFORM
 */

#ifndef REDTEAM_CONFIG_H
#define REDTEAM_CONFIG_H

#include <stdlib.h>
#include <stdbool.h>

// Network scope definition
typedef struct {
    char **target_networks;
    size_t target_count;
    char **exclude_subnets;
    size_t exclude_count;
} NetworkScope;

// Profile definition
typedef struct {
    char name[32];
    int resource_usage;  // 0=low, 1=medium, 2=high
    int parallel_threads;
    int timeout_multiplier;
} Profile;

// Agent orchestrator config
typedef struct {
    char name[64];
    int enabled;
    char config_path[256];
} AgentOrchestrator;

// Egress control config
typedef struct {
    int enabled;
    char **dns_whitelist;
    size_t dns_count;
    char egress_guard_mode[32];
} EgressControl;

// Main configuration structure
typedef struct {
    char version[16];
    char general_language[16];
    NetworkScope network_scope;
    Profile profiles[3];
    size_t profile_count;
    AgentOrchestrator orchestrator;
    EgressControl egress_control;
    int debug_mode;
    char log_level[16];
    char base_dir[256];
} RedTeamConfig;

/**
 * @brief Load configuration from file
 * @param config must be initialized struct
 * @param config_path path to config file
 * @return 0 on success, -1 on failure
 */
int config_load(RedTeamConfig *config, const char *config_path);

/**
 * @brief Save configuration to file
 * @param config configuration to save
 * @param config_path path to save
 * @return 0 on success, -1 on failure
 */
int config_save(const RedTeamConfig *config, const char *config_path);

/**
 * @brief Get default configuration path
 * @param buffer output buffer
 * @param size buffer size
 * @return pointer to buffer if success, NULL if failure
 */
char *get_default_config_path(char *buffer, size_t size);

/**
 * @brief Initialize config structure with defaults
 */
void config_init(RedTeamConfig *config);

/**
 * @brief Free resources in config
 */
void config_free(RedTeamConfig *config);

/**
 * @brief Validate configuration
 * @param config configuration to validate
 * @return 0 if valid, -1 if invalid
 */
int config_validate(const RedTeamConfig *config);

/**
 * @brief Get profile by name
 */
Profile *get_profile_by_name(RedTeamConfig *config, const char *name);

/**
 * @brief Get active profile
 */
Profile *get_active_profile(RedTeamConfig *config);

/**
 * @brief Set active profile
 */
int set_active_profile(RedTeamConfig *config, const char *name);

/**
 * @brief Get configuration value as string
 */
const char *config_get_string(const RedTeamConfig *config, const char *key);

/**
 * @brief Get configuration value as integer
 */
int config_get_int(const RedTeamConfig *config, const char *key, int default_value);

/**
 * @brief Set configuration value
 */
int config_set_string(RedTeamConfig *config, const char *key, const char *value);

/**
 * @brief Check if configuration is loaded
 */
int config_is_loaded(const RedTeamConfig *config);

#endif // REDTEAM_CONFIG_H
