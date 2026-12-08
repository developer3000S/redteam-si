#include "egress.h"
#include "../core/logger.h"
int egress_configure(const char* p) { rt_logger_log(RT_LOG_INFO,"infra","egress_configure","Настройка egress: %s", p); return 0; }
int egress_check(const char* d) { rt_logger_log(RT_LOG_DEBUG,"infra","egress_check","Проверка egress: %s", d); return 0; }
int egress_is_dns_allowed(const char* d) { rt_logger_log(RT_LOG_DEBUG,"infra","egress_is_dns_allowed","DNS %s", d); return 1; }
int egress_is_port_forbidden(int port) { rt_logger_log(RT_LOG_DEBUG,"infra","egress_is_port_forbidden","Порт %d", port); return 0; }
