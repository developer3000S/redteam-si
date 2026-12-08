#include "cve_db.h"
#include "../core/logger.h"
#include <stdlib.h>
int cve_db_load(const char* p) { rt_logger_log(RT_LOG_INFO,"intel","cve_db_load","CVE база: %s", p); return 0; }
void* cve_lookup(const char* id) { rt_logger_log(RT_LOG_DEBUG,"intel","cve_lookup","CVE: %s", id); return NULL; }
int cve_lookup_by_severity(const char* s, char*** e, int* c) { rt_logger_log(RT_LOG_DEBUG,"intel","cve_lookup_by_severity","Severity: %s", s); if(c) *c=0; if(e) *e=NULL; return 0; }
void cve_db_destroy(void) { rt_logger_log(RT_LOG_DEBUG,"intel","cve_db_destroy","Удаление CVE"); }
