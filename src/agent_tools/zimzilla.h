#ifndef REDTEAM_AGENT_TOOLS_ZIMZILLA_H
#define REDTEAM_AGENT_TOOLS_ZIMZILLA_H
int zimzilla_run(const char* task);
int zimzilla_write_code(const char* filename, const char* content);
int zimzilla_validate_code(const char* filename);
int zimzilla_test_code(const char* filename);
#endif
