#include "headers/unpack.h"
#include "headers/repo.h"
#include "headers/util.h"
#include "headers/error.h"
#include "headers/objects.h"
#include <linux/limits.h>
#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>


char* isValidId(char* commit_id){

    local_repo* repo = load_repo();

    struct dirent *entry;
    char buffer[10];
    
    while((entry = readdir(repo->commits)) != NULL){

        if((strcmp(".", entry->d_name)) == 0 || (strcmp("..", entry->d_name)) == 0) continue;

        get_commit_id(entry->d_name, buffer);
        
        if(strcmp(buffer, commit_id) == 0) return entry->d_name;

    }

    return NULL;


    close_repo(repo);
}

void unpack(char* commit_id){

    char* commit_hash;
    commit_t* commit_obj;
    FILE* tree;
    FILE* blob_ptr;
    blob_t* blob;
    char cwd[PATH_MAX];
    char commit_path[PATH_MAX];
    char file_path[PATH_MAX];
    char file_name[PATH_MAX];
    char* path;
    char* buffer_ptr;

    getcwd(cwd, sizeof(cwd));

    char buffer[100];
    char blob_path[PATH_MAX];
    

    if(!(is_init())){
        Error_Message(UNINIT_REPO);
        return;
    }

    if((commit_hash = isValidId(commit_id)) == NULL){
        Error_Message(INVALID_ID);
        return;
    }

    commit_obj = get_commit_obj(commit_hash);

    tree = get_tree(commit_obj->tree_ref);

    //mkdir(commit_obj->commit_message, 0777);

    fgets(buffer, sizeof(buffer), tree);
    
    while(fgets(buffer, sizeof(buffer), tree)){

        snprintf(blob_path, sizeof(blob_path), "%s/%s", BLOB, buffer);
        blob_path[strlen(blob_path) - 1] = 0;

        blob = read_blob(blob_path);

        snprintf(file_path, sizeof(file_path), "%s", extract_path(blob->header));

        separate_path_and_file(file_path, commit_path, file_name);

        buffer_ptr = commit_msg_insert(cwd, commit_path, commit_obj->commit_message);

        //printf("%s\n%s\n%s\n%s\n", file_path, commit_path, file_name, buffer_ptr);

        snprintf(file_path, sizeof(file_path), "mkdir -p %s", buffer_ptr);

        //printf("file path: %s\ncommit path: %s\nbuffer_ptr:= %s\n", file_path, commit_path, buffer_ptr);
    
        if(!(path_exists(buffer_ptr))){
            system(file_path);
        }

        file_name[strlen(file_name) - 1] = '\0';

        snprintf(commit_path, sizeof(commit_path), "%s/%s", buffer_ptr, file_name);

        blob_ptr = fopen(commit_path, "wb");

        fwrite(blob->data, 1, blob->data_size, blob_ptr);

        fclose(blob_ptr);

        // snprintf(file_path, sizeof(file_path), "%s/%s", buffer_ptr, file_name);

        // printf("%s\n", file_path);

        free(blob->data);
        free(blob);
        
    }
    
    free(commit_obj);
    fclose(tree);
}