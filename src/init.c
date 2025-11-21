#include "headers/init.h"
#include "headers/util.h"
#include "headers/error.h"
#include <stdlib.h>
#include <stdio.h>
#include <linux/limits.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>

bool build_repo(void){
    if((mkdir(BASE_REPO, 0777) == -1) || (mkdir(OBJECTS, 0777) == -1)){
        return false;
    }

    if((mkdir(BLOB, 0777) == -1) || (mkdir(COMMIT_OBJ, 0777) == -1) || (mkdir(TREE_OBJ, 0777) == -1)){
        return false;
    }

    char* files[] = {HEAD, INDEX, REF, PACK_CHAIN, CACHE, BUFFER};

    for(int i=0; i<6; i++){
        FILE* fp = fopen(files[i], "w");
        if (files[i] == HEAD){
            fprintf(fp, "NULL");
        }
        fclose(fp);
    }

    return true;

}


void init(void){
    if(!(check_repo())){
        bool is_init = build_repo();
        
        if(is_init){
            printf("Empty Local Repository initialized\n\nuse <status> to get information\n");
        }else{
            perror("Error Building local repository");
        }

    }else{
        printf("Local Repository already initialized\n\nuse <status> to get information\n");
    }
    
}