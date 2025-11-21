#ifndef REPO_H
#define REPO_H

#include <stdio.h>
#include <dirent.h>

#define BASE_REPO "./.mirror"
#define OBJECTS BASE_REPO "/objects"
#define BLOB OBJECTS "/blob"
#define COMMIT_OBJ OBJECTS "/commits"
#define TREE_OBJ OBJECTS "/trees"
#define INDEX BASE_REPO "/index"
#define REF BASE_REPO "/ref"
#define HEAD BASE_REPO "/HEAD"
#define PACK_CHAIN BASE_REPO "/pack_chain"
#define CACHE BASE_REPO "/cache"
#define BUFFER BASE_REPO "/buffer"

typedef enum {
    UNINIT, EMPTY_REPO, UNSTAGED, STAGED, PACKED, EOS
}repo_status;


typedef struct {
    DIR* base_repo;
    DIR* objects;
    DIR* blob;
    DIR* trees;
    DIR* commits;

    FILE* head;
    FILE* index;
    FILE* ref;
    FILE* pack_chain;
    FILE* cache;
    FILE* buffer;

    repo_status status;

}local_repo;

#endif // REPO_H