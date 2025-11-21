#ifndef PACK_H
#define PACK_H

#include "headers/repo.h"
#include <stdio.h>
#include <stdbool.h>


void pack(char* message);

bool isvalidMsg(char* commit_msg);

#endif // PACK_H