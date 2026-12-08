#ifndef REDTEAM_INTEL_INTEL_H
#define REDTEAM_INTEL_INTEL_H
#include "redteam.h"
int threat_intel_collect(const char* target, char** intel, int* count);
int mitre_attack_map(int technique_id, char*** techniques, int* count);
#endif
