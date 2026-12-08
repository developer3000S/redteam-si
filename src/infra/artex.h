#ifndef REDTEAM_INFRA_ARTEX_H
#define REDTEAM_INFRA_ARTEX_H
#include "redteam.h"
int artex_setup(const char* name, int docker_mode);
int artex_teardown(const char* name);
#endif
