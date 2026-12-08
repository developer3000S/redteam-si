#ifndef REDTEAM_INFRA_SANDBOX_H
#define REDTEAM_INFRA_SANDBOX_H
#include "redteam.h"
int sandbox_launch(const char* name);
int sandbox_cleanup(const char* name);
#endif
