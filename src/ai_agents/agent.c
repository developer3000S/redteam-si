#include "agent.h"
#include "../core/logger.h"
#include <stdlib.h>
#include <string.h>

// Создание агента
agent_instance_t* agent_create(const char* name, const char* scope, agent_priority_t priority, const char* report_format) {
    agent_instance_t* agent = calloc(1, sizeof(agent_instance_t));
    if (agent == NULL) {
        return NULL;
    }

    agent->name = strdup(name ? name : "default");
    agent->scope = strdup(scope ? scope : "in");
    agent->priority = priority;
    agent->running = 0;
    agent->report_format = strdup(report_format ? report_format : "json");
    agent->evidence_dir = strdup("/tmp/redteam/agents");

    rt_logger_log(RT_LOG_INFO, "ai_agents", "agent_create", "Создан агент: %s, scope=%s",
                  agent->name, agent->scope);

    return agent;
}

// Запуск агента
int agent_run(agent_instance_t* agent) {
    if (agent == NULL) {
        return -1;
    }
    if (agent->running) {
        rt_logger_log(RT_LOG_WARN, "ai_agents", "agent_run", "Агент %s уже запущен", agent->name);
        return -1;
    }

    rt_logger_log(RT_LOG_INFO, "ai_agents", "agent_run", "Запуск агента %s", agent->name);
    agent->running = 1;
    // TODO: В реальности здесь будет запуск процесса агента
    return 0;
}

// Стоп агента
int agent_stop(agent_instance_t* agent) {
    if (agent == NULL) {
        return -1;
    }

    rt_logger_log(RT_LOG_INFO, "ai_agents", "agent_stop", "Остановка агента %s", agent->name);
    agent->running = 0;
    return 0;
}

// История агента (заглушка)
int agent_history(agent_instance_t* agent, char** history) {
    if (agent == NULL || history == NULL) {
        return -1;
    }
    // TODO: Загрузить историю из логов
    return 0;
}

// Уничтожение агента
void agent_destroy(agent_instance_t* agent) {
    if (agent == NULL) {
        return;
    }

    if (agent->name) free(agent->name);
    if (agent->scope) free(agent->scope);
    if (agent->report_format) free(agent->report_format);
    if (agent->evidence_dir) free(agent->evidence_dir);

    rt_logger_log(RT_LOG_INFO, "ai_agents", "agent_destroy", "Уничтожен агент %s", agent->name);
    free(agent);
}
