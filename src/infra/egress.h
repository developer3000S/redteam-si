#ifndef REDTEAM_INFRA_EGRESS_H
#define REDTEAM_INFRA_EGRESS_H
#include "redteam.h"
int egress_configure(const char* config_path);
int egress_check(const char* destination);
int egress_is_dns_allowed(const char* dns);
int egress_is_port_forbidden(int port);
#endif
