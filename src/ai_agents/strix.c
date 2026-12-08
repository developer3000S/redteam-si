#include "strix.h"
#include "../core/logger.h"
#include <stdlib.h>

int strix_init(void) {
    rt_logger_log(RT_LOG_INFO, "ai_agents", "strix_init", "Инициализация Strix");
    // Заглушка
    return 0;
}

int strix_launch(agent_instance_t* agent) {
    if (agent == NULL) return -1;
    rt_logger_log(RT_LOG_INFO, "ai_agents", "strix_launch", "Запуск Strix на %s", agent->name);
    return agent_run(agent);
}

int strix_config_load(const char* path) {
    rt_logger_log(RT_LOG_INFO, "ai_agents", "strix_config_load", "Загрузка конфига: %s", path);
    return 0;
}
