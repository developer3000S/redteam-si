#include "cai.h"
#include "../core/logger.h"
int cai_init(void) { rt_logger_log(RT_LOG_INFO,"ai_agents","cai_init","Инициализация CAI"); return 0; }
int cai_launch(agent_instance_t* a) { if(!a) return -1; rt_logger_log(RT_LOG_INFO,"ai_agents","cai_launch","Запуск CAI: %s", a->name); return agent_run(a); }
