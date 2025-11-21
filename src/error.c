#include "headers/error.h"
#include <stdio.h>


const char* Errors[] = {
    [NO_SUBCOMMAND] = "No-SubCommand provided\n\n use case: mirror <sub-command>\n\ncommon sub-commands: <init> <status>\n",
    [INVALID_COMMAND] = "No Such Sub-command\n\ncommon sub-commands: <init> <status>\n",
    [NO_INFO] = "Command Expect additional information\n",
    [UNINIT_REPO] = "Repository uninitialized\n\nuse: <init> to initialize\n",
    [LOCAL_REPO_ERROR] = "Error in local repository\n",
    [UNSTAGED_ERR] = "LOCAL REPO UNSTAGED\n\nuse: <add> to stage the repo\n",
    [NO_COMMITS] = "No commits yet\n",
    [INVALID_ID] = "invalid commit id\n\ncheck using <log> for correct id\n",
    [INVALID_COMMIT_MSG] = "Invalid commit message don't use . or space\n"
};


void Error_Message(Error_type type){
   fprintf(stderr, Errors[type]);
}