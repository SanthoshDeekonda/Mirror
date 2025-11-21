#ifndef MIRROR_H
#define MIRROR_H


#include <stdbool.h>
#include "headers/init.h"
#include "headers/status.h"
#include "headers/add.h"
#include "headers/pack.h"
#include "headers/unpack.h"
#include "headers/log_command.h"
#include "headers/error.h"

typedef enum commands{
    INIT, STATUS, ADD, PACK, LOG, UNPACK, NONE
}Commands_t;



typedef void (*info_command)(char*);
typedef void (*no_info_command)(void);


typedef struct {
    Commands_t c_type;
    const char* c_name;
    bool c_info;

    union {
        info_command info_func;
        no_info_command no_info_func;
    }c_func;

}Command;

Command parse_cmd(char* argv[]);
void launch_activity(Command cmd, char* info[], int argc);

#endif