#ifndef ERROR_H
#define ERROR_H

#include "headers/mirror.h"

typedef enum {
    NO_SUBCOMMAND, INVALID_COMMAND, NO_INFO, UNINIT_REPO, LOCAL_REPO_ERROR, UNSTAGED_ERR, NO_COMMITS, INVALID_ID, INVALID_COMMIT_MSG
}Error_type;

void Error_Message(Error_type type);

#endif // ERROR_H