#ifndef REDTEAM_AI_AGENTS_STRIX_H
#define REDTEAM_AI_AGENTS_STRIX_H

#include "agent.h"

// Функции для агента Strix
int strix_init(void);
int strix_launch(agent_instance_t* agent);
int strix_config_load(const char* path);

#endif // REDTEAM_AI_AGENTS_STRIX_H
