#ifndef REDTEAM_AI_AGENTS_AEGIS_H
#define REDTEAM_AI_AGENTS_AEGIS_H

#include "agent.h"

int aegis_init(void);
int aegis_launch(agent_instance_t* agent);
int aegis_config_load(const char* path);

#endif // REDTEAM_AI_AGENTS_AEGIS_H
