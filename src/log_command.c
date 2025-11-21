#include "headers/log_command.h"
#include "headers/util.h"
#include "headers/error.h"
#include "headers/objects.h"
#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>


void log_command(void){

    if(!(is_init())){
        Error_Message(UNINIT_REPO);
        return;
    }

    local_repo* repo = load_repo();
    struct dirent *entry;
    commit_t* commit_obj;
    char buffer[256];
    char commit_id[9];

    if(!(cmt_obj_exsist(repo))){
        Error_Message(NO_COMMITS);
        return;
    }

    rewinddir(repo->commits);
    printf("\ncommit logs:\n\n");
    while(fgets(buffer, sizeof(buffer), repo->pack_chain)){
        buffer[strcspn(buffer, "\n")] = 0;
        commit_obj = get_commit_obj(buffer);
        strncpy(commit_id, buffer, 9);
        commit_id[9] = '\0';
        printf("%s - %s\n", commit_obj->commit_message, commit_id);
        free(commit_obj);
    }
    close_repo(repo);
}