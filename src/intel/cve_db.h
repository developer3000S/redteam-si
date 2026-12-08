#ifndef REDTEAM_INTEL_CVE_DB_H
#define REDTEAM_INTEL_CVE_DB_H
#include "redteam.h"
int cve_db_load(const char* path);
void* cve_lookup(const char* cve_id);
int cve_lookup_by_severity(const char* severity, char*** entries, int* count);
void cve_db_destroy(void);
#endif
