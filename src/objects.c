#include "headers/objects.h"
#include "headers/sha.h"
#include "headers/util.h"
#include <linux/limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>


char* compute_hash(unsigned char* obj, size_t obj_size){

    SHA256_CTX ctx;
    uint8_t hash[32];
    sha256_init(&ctx);
    sha256_update(&ctx, (uint8_t*)obj, obj_size);
    sha256_final(&ctx, hash);

    char* obj_hash = (char*)malloc(65);

    for (int i = 0; i < 32; i++) {
        sprintf(obj_hash + (i * 2), "%02x", hash[i]);
    }
    obj_hash[64] = '\0';

    return obj_hash;

}

unsigned char* get_raw_data(FILE* fp, size_t* raw_data_size){

    *raw_data_size = getFileSize(fp);

    if(*raw_data_size == 0) return NULL;

    unsigned char* data = (unsigned char*)malloc(*raw_data_size);

    size_t bytes_Read = fread(data, 1, *raw_data_size, fp);

    if (bytes_Read != *raw_data_size){
        free(data);
        return NULL;
    } 

    return data;
    
}


unsigned char* make_blob_data(unsigned char* raw_data, size_t raw_data_size, size_t* blob_size, const char* path){
    
    char header[65];

    int header_len = snprintf(header, sizeof(header), "blob %zu %s ", raw_data_size, path);

    *blob_size = header_len + 1 + raw_data_size;

    unsigned char* blob = (unsigned char*)malloc(*blob_size);

    memcpy(blob, header, header_len);

    blob[header_len] = '\0';

    memcpy(blob + header_len + 1, raw_data, raw_data_size);

    return blob;

}

bool is_blob_exsist(local_repo* repo, char* hash){
    struct dirent* obj;

    rewinddir(repo->blob);

    while((obj = readdir(repo->blob)) != NULL){
        if((strcmp(obj->d_name, ".") == 0) || (strcmp(obj->d_name, "..")== 0)) continue;

        if((strcmp(obj->d_name, hash)) == 0) return true;

    }

    return false;
}

bool is_staged(local_repo* repo){
    struct dirent *entry;
    rewinddir(repo->blob);

    while((entry = readdir(repo->blob)) != NULL){
        if(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
        
        return true;
    }

    return false;

}

void build_tree(local_repo* repo){

    repo->cache = freopen(CACHE, "w+", repo->cache);
    struct dirent* entry;
    char tree_buffer[PATH_MAX];
    char buffer[70];
    fprintf(repo->cache, "<%s>:\n", "tree");
    
    // rewinddir(repo->blob);
    // while((entry = readdir(repo->blob)) != NULL){
    //     if(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
    //     fprintf(repo->cache, "%s\n", entry->d_name);
    // }

    while(fgets(buffer, sizeof(buffer), repo->buffer)){
        fprintf(repo->cache, "%s", buffer);
    }

    size_t tree_size;
    unsigned char* tree_ = get_raw_data(repo->cache, &tree_size);
    char* tree_hash = compute_hash(tree_, tree_size);

    
    snprintf(tree_buffer, sizeof(tree_buffer), "%s/%s", TREE_OBJ, tree_hash);

    FILE* tree = fopen(tree_buffer, "w");

    fwrite(tree_, 1, tree_size, tree);

    fprintf(repo->ref, "ref:\n%s", tree_hash);

    free(tree_hash);
    free(tree_);
}

void build_commit_obj(local_repo* repo, char* commit_msg){
    char tree_hash[65];
    size_t commit_size;
    char commit_buffer[PATH_MAX];

    fprintf(repo->cache, "<commit>\n%s\n", commit_msg);
    fseek(repo->ref, 5, SEEK_SET);
    fgets(tree_hash, sizeof(tree_hash), repo->ref);

    fprintf(repo->cache, "%s\n", tree_hash);

    unsigned char* commit_data = get_raw_data(repo->cache, &commit_size);
    char* commit_hash = compute_hash(commit_data, commit_size);

    if(!(check_commit(commit_hash, repo))) return;

    snprintf(commit_buffer, sizeof(commit_buffer), "%s/%s", COMMIT_OBJ, commit_hash);

    FILE* commit = fopen(commit_buffer, "w");

    fwrite(commit_data, 1, commit_size, commit);

    repo->head = freopen(HEAD, "w+", repo->head);
    repo->pack_chain = freopen(PACK_CHAIN, "a+", repo->pack_chain);

    fputs(commit_hash, repo->head);
    fprintf(repo->pack_chain, "%s\n", commit_hash);

    repo->cache = freopen(CACHE, "w+", repo->cache);
    free(commit_data);
    free(commit_hash);

}

commit_t* get_commit_obj(char* obj_hash){

    commit_t* commit_obj = (commit_t*)malloc(sizeof(commit_t));
    char commit_path[PATH_MAX];
    char buffer[256];
    snprintf(commit_path, sizeof(commit_path), "%s/%s", COMMIT_OBJ, obj_hash);

    FILE* commit_f = fopen(commit_path, "r");

    strcpy(commit_obj->commit_hash, obj_hash);
    
    fseek(commit_f, 9, SEEK_SET);
    
    if (fgets(buffer, sizeof(buffer), commit_f)) {
        buffer[strcspn(buffer, "\n")] = 0;
        strcpy(commit_obj->commit_message, buffer);
    }

    if (fgets(buffer, sizeof(buffer), commit_f)) {
        buffer[strcspn(buffer, "\n")] = 0; 
        strcpy(commit_obj->tree_ref, buffer);
    }


    fclose(commit_f);
    return commit_obj;

}

blob_t *read_blob(const char *blob) {


    FILE *fp = fopen(blob, "rb");
    
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    unsigned char *buffer = malloc(size);

    fread(buffer, 1, size, fp);
    fclose(fp);

    blob_t *blob_obj = malloc(sizeof(blob_t));

    size_t header_len = strlen((char *)buffer);

    memcpy(blob_obj->header, buffer, header_len + 1);
    blob_obj->data_size = size - (header_len + 1);
    blob_obj->data = malloc(blob_obj->data_size);
    memcpy(blob_obj->data, buffer + header_len + 1, blob_obj->data_size);

    free(buffer);
    return blob_obj;
}