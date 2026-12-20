#include "mini_find.h"

bool size_check(struct FOLDER *file){

    if(file->capasity > file->count-500){
        return true;
    }else{
        size_t capp=file->capasity;
        size_t new_capasity= capp * 2;
        char **temp=realloc(file->file_name,new_capasity * sizeof(char *));
        printf("fuckk");
        if(temp == NULL){
            perror("realloc");
            return false;
        }

        file->file_name=temp;
        file->capasity=new_capasity;
    }
    return true;
}