#ifndef INIT_H
#define INIT_H

#include <dirent.h>
#include <sys/stat.h>
#include "headers/repo.h"
#include <stdbool.h>


void init(void);
bool build_repo(void);

#endif // INIT_H