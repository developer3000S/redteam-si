#include "clawfast.h"
#include "../core/logger.h"
int clawfast_init(void) { rt_logger_log(RT_LOG_INFO,"ai_agents","clawfast_init","Инициализация ClawFast"); return 0; }
int clawfast_launch(agent_instance_t* a) { if(!a) return -1; rt_logger_log(RT_LOG_INFO,"ai_agents","clawfast_launch","Запуск ClawFast: %s", a->name); return agent_run(a); }
