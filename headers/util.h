#ifndef UTIL_H
#define UTIL_H

#include <stdbool.h>
#include "headers/repo.h"

bool check_repo();

local_repo* load_repo();

void close_repo(local_repo* repo);

bool is_empty(local_repo* repo);

bool is_init();

void iterate_dir(const char* path, FILE* index);

size_t getFileSize(FILE* fp);

bool check_commit(char* commit_hash, local_repo* repo);

bool cmt_obj_exsist(local_repo* repo);

char* get_commit_id(char* commit_hash, char* buffer);

FILE* get_tree(char* commit_hash);

void separate_path_and_file(const char *fullpath, char *path, char *file);

char* extract_path(char* header);

char* commit_msg_insert(const char* cwd, const char* path, const char* commit_msg);

int path_exists(const char *path);


#endif // UTIL_H