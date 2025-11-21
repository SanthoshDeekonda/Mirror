#ifndef OBJECTS_H
#define OBJECTS_H

#include "headers/repo.h"
#include <stdio.h>
#include <stdbool.h>

typedef struct commit{
    char commit_message[256];
    char tree_ref[65];
    char commit_hash[65];
}commit_t;

typedef struct {
    char header[128];
    unsigned char *data;
    size_t data_size;
}blob_t;

char* compute_hash(unsigned char* obj, size_t obj_size);

unsigned char* get_raw_data(FILE* fp, size_t* raw_data_size);
unsigned char* make_blob_data(unsigned char* raw_data, size_t raw_data_size, size_t* blob_size, const char* path);

void make_blob_object(char* hash, unsigned char* blob_data, local_repo* repo, size_t blob_size);

bool is_blob_exsist(local_repo* repo, char* hash);

bool is_staged(local_repo* repo);

void build_tree(local_repo* repo);

void build_commit_obj(local_repo* repo, char* commit_msg);

commit_t* get_commit_obj(char* obj_hash);

blob_t *read_blob(const char *filename);



#endif // OBJECTS_H
