#include "headers/pack.h"
#include "headers/objects.h"
#include "headers/util.h"
#include "headers/error.h"
#include <string.h>



bool isvalidMsg(char* commit_msg){

    if (strchr(commit_msg, ' ') != NULL) return false;
    if (strchr(commit_msg, '.') != NULL) return false;

    return true;

}



void pack(char* message){

    if(!(isvalidMsg(message))){
        Error_Message(INVALID_COMMIT_MSG);
        return;
    }

    if(!(is_init())){
        Error_Message(UNINIT_REPO);
        return;
    }
    
    local_repo* repo = load_repo();
    if(!(is_staged(repo))){
        Error_Message(UNSTAGED_ERR);
        close_repo(repo);
        return;
    }

    build_tree(repo);
    repo->cache = freopen(CACHE, "w+", repo->cache);

    build_commit_obj(repo, message);
    
    close_repo(repo);
}

