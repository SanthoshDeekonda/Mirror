#ifndef LOG_H
#define LOG_H

#include "headers/repo.h"
#include <stdbool.h>

void log_command(void);

bool cmt_obj_exsist(local_repo* repo);

#endif //LOG_H