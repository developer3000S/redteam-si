#include "sandbox.h"
#include "../core/logger.h"
int sandbox_launch(const char* name) { rt_logger_log(RT_LOG_INFO,"infra","sandbox_launch","Запуск sandbox: %s", name); return 0; }
int sandbox_cleanup(const char* name) { rt_logger_log(RT_LOG_INFO,"infra","sandbox_cleanup","Ремонт sandbox: %s", name); return 0; }
