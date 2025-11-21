#include "headers/util.h"
#include "headers/error.h"
#include "headers/repo.h"
#include "headers/sha.h"
#include "headers/objects.h"
#include <linux/limits.h>
#include <unistd.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <linux/limits.h>


bool check_repo(){
    DIR* repo = opendir(BASE_REPO);
    DIR* objects = opendir(OBJECTS);
    DIR* blobs = opendir(BLOB);
    DIR* trees = opendir(TREE_OBJ);
    DIR* commits = opendir(COMMIT_OBJ);

    bool status = true;

    if (!repo || !objects || !blobs || !trees || !commits){

        status =  false;
    }


    if((access(HEAD, F_OK)) || (access(INDEX, F_OK)) || (access(REF, F_OK)) || (access(PACK_CHAIN, F_OK)) || (access(CACHE, F_OK)) || (access(BUFFER, F_OK))){
        
        status =  false;
    }

    closedir(repo);
    closedir(objects);
    closedir(trees);
    closedir(blobs);
    closedir(commits);
    
    return status;
}

local_repo* load_repo(){
    local_repo* repo = (local_repo*) malloc(sizeof(local_repo));

    repo->base_repo = opendir(BASE_REPO);
    repo->objects = opendir(OBJECTS);
    repo->blob = opendir(BLOB);
    repo->commits = opendir(COMMIT_OBJ);
    repo->index = fopen(INDEX, "r+");
    repo->head = fopen(HEAD, "r+");
    repo->ref = fopen(REF, "r+");
    repo->pack_chain = fopen(PACK_CHAIN, "r+");
    repo->cache = fopen(CACHE, "r+");
    repo->buffer = fopen(BUFFER, "r+");

    repo->status = EMPTY_REPO;

    return repo;
    
}

void close_repo(local_repo* repo){
    fclose(repo->head);
    fclose(repo->index);
    fclose(repo->pack_chain);
    fclose(repo->ref);
    fclose(repo->cache);
    fclose(repo->buffer);
    closedir(repo->objects);
    closedir(repo->base_repo);

    free(repo);
}

bool is_init(){
    if(access(".mirror", F_OK) == 0){
        return true;
    }

    return false;
}

bool is_empty(local_repo* repo){
    char buf[256];
    fgets(buf, sizeof(buf), repo->head);

    return !(strcmp("NULL", buf))?true:false;
    
}

void iterate_dir(const char* path, FILE* index){
    DIR* dir = opendir(path);

    struct dirent* di;
    char base_path[PATH_MAX];
    struct stat buf;

    char pwd[PATH_MAX];
    getcwd(pwd, sizeof(pwd));

    while((di = readdir(dir)) != NULL){

        if(strcmp(di->d_name, ".") == 0 || strcmp(di->d_name, "..") == 0) continue;
        if(strcmp(di->d_name, ".mirror") == 0) continue;

        snprintf(base_path, sizeof(base_path), "%s/%s", path, di->d_name);

        if(stat(base_path, &buf) == 0){
            if(S_ISDIR(buf.st_mode)){
                
                iterate_dir(base_path, index);
            }else{
                fprintf(index, "%s/%s\n", pwd, base_path);
            }
        }else{
            fprintf(stderr, "Somethin went wrong while Staging %s", base_path);
            closedir(dir);
            return;
        }
    }

    closedir(dir);
}

size_t getFileSize(FILE* fp){
    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    rewind(fp);
    return (size_t) filesize;
}

bool check_commit(char* commit_hash, local_repo* repo){

    char head[65];

    fgets(head, sizeof(head), repo->head);

    if(strcmp(head, "NULL") == 0) return true;

    if(strcmp(head, commit_hash) == 0) return false;

    return true;

}

bool cmt_obj_exsist(local_repo* repo){
    fseek(repo->pack_chain, 0, SEEK_END);
    size_t size = ftell(repo->pack_chain);
    rewind(repo->pack_chain);
    return size > 0;
}

char* get_commit_id(char* commit_hash, char* buffer){

    strncpy(buffer, commit_hash + 0, 9);
    buffer[9] = '\0';

}

FILE* get_tree(char* commit_hash){

    char buffer[PATH_MAX];

    snprintf(buffer, sizeof(buffer), "%s/%s", TREE_OBJ, commit_hash);

    FILE* tree = fopen(buffer, "r+");

    return tree;
}

void separate_path_and_file(const char *fullpath, char *path, char *file) {
    const char *last_slash = strrchr(fullpath, '/');

    if (last_slash == NULL) {
        strcpy(path, ".");
        strcpy(file, fullpath);
        return;
    }

    strcpy(file, last_slash + 1);

    size_t len = last_slash - fullpath;
    strncpy(path, fullpath, len);
    path[len] = '\0';
}

char* extract_path(char* header){

    char* first_space = strchr(header, ' ');
    char* second_space = strchr(first_space + 1, ' ');

    char* path = second_space + 1;

    path[strcspn(path, "\n")] = '\0';

    return path;
}

char* commit_msg_insert(const char* cwd, const char* path, const char* commit_msg){
    static char result[PATH_MAX];
    const char* remaining = path + strlen(cwd);

    snprintf(result, sizeof(result),"%s/%s%s",cwd, commit_msg, remaining);

    return result;
}

int path_exists(const char *path){
    struct stat st;
    return stat(path, &st) == 0;
}
