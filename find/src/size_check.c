#include "mini_find.h"

bool size_check(struct FOLDER *file){

    if(file->capasity > file->count){
        return true;
    }else{
        int capp=file->capasity;

        char **temp=realloc(file->file_name, capp * 2 * sizeof(char *));

        if(temp == NULL){
            perror("realloc");
            return false;
        }

        file->file_name=temp;
        file->count=capp * 2;
    }
    return true;
}