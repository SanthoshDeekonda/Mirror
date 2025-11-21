#include "headers/mirror.h"
#include <stdio.h>


int main(int argc, char* argv[]){
    
    if (argc < 2){
        Error_Message(NO_SUBCOMMAND);
        return 1;
    }

    Command cmd = parse_cmd(argv);

    launch_activity(cmd, argv, argc);


    return 0;
}