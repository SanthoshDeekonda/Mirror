#include "headers/add.h"
#include "headers/error.h"
#include "headers/objects.h"
#include <unistd.h>
#include <linux/limits.h>
#include <stdio.h>
#include <sys/stat.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>


info_type isValidInfo(char* info){

    if(strcmp(info, ".") == 0) return EVERYTHING;
    if(strcmp(info, ".mirror") == 0) return INVALID_T;

    char cwd[PATH_MAX];
    char file_path[PATH_MAX];

    if(getcwd(cwd, sizeof(cwd)) == NULL){
        perror("Error");
        return INVALID_T;
    } 


    if(realpath(info, file_path) == NULL){
        perror("Error");
        return INVALID_T;
    }


    if(strncmp(cwd, file_path, strlen(cwd)) != 0) return INVALID_T;

    struct stat buf;

    stat(info, &buf);

    if(S_ISDIR(buf.st_mode)){
        return DIR_T;
    }

    return FILE_T;

}

bool write_index(info_type type, char* info){

    if(!(check_repo())){
        Error_Message(LOCAL_REPO_ERROR);
        return false;
    }

    local_repo* repo = load_repo();
    FILE* index = fopen(INDEX, "w");
    char pwd[PATH_MAX];
    getcwd(pwd, sizeof(pwd));
    
    switch (type)
    {
        case FILE_T:
            fprintf(index, "%s/%s\n",pwd ,info);
            fclose(index);
            break;
        case DIR_T:
        case EVERYTHING:
            iterate_dir(info, repo->index);
            break;
        default:
            fprintf(stderr, "%s", "Something Went Worng!\n");
            close_repo(repo);
            return false;
    }

    close_repo(repo);

    return true;
}

void stage_repo(local_repo* repo){
    char buffer[PATH_MAX];
    char temp_buffer[PATH_MAX];
    FILE* fp;
    FILE* blob_holder;

    rewind(repo->index);
    repo->buffer = freopen(BUFFER, "w+", repo->buffer);

    while(fgets(buffer, sizeof(buffer), repo->index)){
        
        buffer[strcspn(buffer, "\n")] = '\0';

        fp = fopen(buffer, "r");

        size_t file_size;
        size_t blob_size;

        unsigned char* raw_data = get_raw_data(fp, &file_size);

        unsigned char* blob = make_blob_data(raw_data, file_size, &blob_size, buffer);
        
        char* hash = compute_hash(blob, blob_size);

        fprintf(repo->cache, "%s\n", hash);

        if(!(is_blob_exsist(repo, hash))){
            snprintf(temp_buffer, sizeof(temp_buffer), "%s/%s", BLOB, hash);
            blob_holder = fopen(temp_buffer, "w");

            fwrite(blob, 1, blob_size, blob_holder);
            fclose(blob_holder);
        }

        fprintf(repo->buffer, "%s\n", hash);
        
        fclose(fp);
        free(raw_data);
        free(blob);
        free(hash);
    }

}

void clean_path(local_repo* repo){

    char buffer[PATH_MAX];
    size_t *cache_size;
    

    while(fgets(buffer, sizeof(buffer), repo->index)){

        buffer[strcspn(buffer, "\n")] = '\0';

        char *pos = strstr(buffer, "/./");
        if (pos) {
            memmove(pos + 1, pos + 3, strlen(pos + 3) + 1);
        }

        
        fprintf(repo->cache, "%s\n", buffer);
    }

    rewind(repo->cache);
    repo->index = freopen(INDEX, "w+", repo->index);

    while (fgets(buffer, sizeof(buffer), repo->cache)) {
        fputs(buffer, repo->index);
    }
    repo->cache = freopen(CACHE, "w+", repo->cache);

}

void add(char* info){
    if(!(is_init())){
        Error_Message(UNINIT_REPO);
        return;
    }

    info_type type = isValidInfo(info);
    bool path_flag = (strcmp(info, ".") == 0)?true:false;
    if(write_index(type, info)){
        local_repo* repo = load_repo();
        repo->cache = freopen(CACHE, "w+", repo->cache);
        if(path_flag){
            clean_path(repo);
        }

        stage_repo(repo);
        close_repo(repo);

        printf("\nFile Stagging Completed\n\n Use <pack> to set version for current staged files\n\nuse case: mirror pack \"<messgae>\"\n");
    
    }


}