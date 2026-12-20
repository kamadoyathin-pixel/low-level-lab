#include "mini_find.h"

void print_result(struct FOLDER *file){
    printf("FILE NAME :\n");
    for(size_t i=0;i<file->count;i++){
        printf("%s\n",file->file_name[i]);
    }

    for(size_t i=0;i<file->count;i++){
        free(file->file_name[i]);
    }
    free(file->file_name);
}