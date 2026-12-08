#include "intel.h"
#include "../core/logger.h"
#include <stdlib.h>
int threat_intel_collect(const char* t, char** i, int* c) { rt_logger_log(RT_LOG_INFO,"intel","threat_intel_collect","Разведка: %s", t); if(i) *i=NULL; if(c) *c=0; return 0; }
int mitre_attack_map(int id, char*** r, int* c) { rt_logger_log(RT_LOG_DEBUG,"intel","mitre_attack_map","MITRE: %d", id); if(r) *r=NULL; if(c) *c=0; return 0; }
