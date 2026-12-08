#ifndef REDTEAM_AI_AGENTS_AGENT_H
#define REDTEAM_AI_AGENTS_AGENT_H

#include "redteam.h"

// Приоритеты агентов
typedef enum agent_priority {
    AGENT_PRIORITY_LOW,
    AGENT_PRIORITY_NORMAL,
    AGENT_PRIORITY_HIGH
} agent_priority_t;

// Структура агента
typedef struct agent_instance {
    char* name;
    char* scope;
    agent_priority_t priority;
    int running;
    char* evidence_dir;
    char* report_format;
} agent_instance_t;

// API фреймворка
agent_instance_t* agent_create(const char* name, const char* scope, agent_priority_t priority, const char* report_format);
int agent_run(agent_instance_t* agent);
int agent_stop(agent_instance_t* agent);
int agent_history(agent_instance_t* agent, char** history);
void agent_destroy(agent_instance_t* agent);

#endif // REDTEAM_AI_AGENTS_AGENT_H
