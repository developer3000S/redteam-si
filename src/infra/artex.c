#include "artex.h"
#include "../core/logger.h"
int artex_setup(const char* n, int dm) { rt_logger_log(RT_LOG_INFO,"infra","artex_setup","ARTEX: %s, docker=%s", n, dm?"on":"off"); return 0; }
int artex_teardown(const char* n) { rt_logger_log(RT_LOG_INFO,"infra","artex_teardown","Teardown ARTEX: %s", n); return 0; }
