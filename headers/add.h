#ifndef ADD_H
#define ADD_H

#include "headers/repo.h"
#include "headers/util.h"
#include <stdbool.h>

typedef enum {
    FILE_T, DIR_T, EVERYTHING, INVALID_T
}info_type;

info_type isValidInfo(char* info);
void add(char* info);
bool write_index(info_type type, char* info);
void stage_repo(local_repo* repo);
void clean_path(local_repo* repo);

#endif // ADD_H