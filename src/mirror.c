#include "headers/mirror.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>


Command Commands[] = {

    {.c_type = INIT, .c_name = "init", .c_info = false, .c_func.no_info_func = init}, // init command
    {.c_type = STATUS, .c_name = "status", .c_info = false, .c_func.no_info_func = status}, // status command
    {.c_type = ADD, .c_name = "add", .c_info = true, .c_func.info_func = add}, // add command
    {.c_type = PACK, .c_name = "pack", .c_info = true, .c_func.info_func = pack}, // pack command
    {.c_type = LOG, .c_name = "log", .c_info = false, .c_func.no_info_func = log_command}, // log command
    {.c_type = UNPACK, .c_name = "unpack", .c_info = true, .c_func.info_func = unpack},

    {.c_type = NONE, .c_name = NULL, .c_info = false, .c_func.no_info_func = NULL} // Null command "to detect unknown command"

};


Command parse_cmd(char* argv[]){
    for (int i=0; Commands[i].c_type != NONE; i++){
        if(strcmp(argv[1], Commands[i].c_name) == 0){
            return Commands[i];
        }
    }

    return Commands[5];
}

void launch_activity(Command cmd, char* info[], int argc){

    if(cmd.c_type == NONE){
        Error_Message(INVALID_COMMAND);
        exit(1);
    }

    if (cmd.c_info){
        if(argc < 3){
            Error_Message(NO_INFO);
            exit(1);
        }else{
            cmd.c_func.info_func(info[2]);
        }
    }else{
        cmd.c_func.no_info_func();
    }
}