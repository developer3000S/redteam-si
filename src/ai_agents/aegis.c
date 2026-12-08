#include "aegis.h"
#include "../core/logger.h"
#include <stdlib.h>

int aegis_init(void) {
    rt_logger_log(RT_LOG_INFO, "ai_agents", "aegis_init", "Инициализация Aegis");
    return 0;
}

int aegis_launch(agent_instance_t* agent) {
    if (agent == NULL) return -1;
    rt_logger_log(RT_LOG_INFO, "ai_agents", "aegis_launch", "Запуск Aegis на %s", agent->name);
    return agent_run(agent);
}

int aegis_config_load(const char* path) {
    rt_logger_log(RT_LOG_INFO, "ai_agents", "aegis_config_load", "Загрузка конфиг: %s", path);
    return 0;
}
