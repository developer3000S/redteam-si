#ifndef REDTEAM_OFFENSIVE_ATTACKS_H
#define REDTEAM_OFFENSIVE_ATTACKS_H

#include "redteam.h"

// Типы атак
typedef enum attack_type {
    ATTACK_INFO_GATHERING,
    ATTACK_WEB_APP,
    ATTACK_PASSWORD,
    ATTACK_EXPLOITATION,
    ATTACK_POST_EXPLOITATION,
    ATTACK_ANONYMITY,
    ATTACK_STEALTH,
    ATTACK_PERSISTENCE,
    ATTACK_FORENSIC
} attack_type_t;

// Структура инструмента атаки
typedef struct rt_attack_tool {
    const char* name;
    const char* executable;
    const char* flags;
    int requires_root;
} rt_attack_tool_t;

// Функции API
int execute_attack(const char* target, attack_type_t type, const char* profile);
int run_attack_tool(const char* tool_name, const char* target, char** args);
int get_all_attack_tools(rt_attack_tool_t** tools, int* count);

// Конкретные инструменты
int msfconsole_run(const char* target, const char* exploit, const char* payload);
int sqlmap_run(const char* target, const char* url, const char* techniques);
int hydra_run(const char* target, const char* service, const char* wordlist);
int aircrack_run(const char* target, const char* mode, const char* wordlist);

#endif // REDTEAM_OFFENSIVE_ATTACKS_H
