// check for if alredy defied

#ifndef MINI_FIND_H
#define MINI_FIND_H

// main

#include "stdio.h"
#include "stdbool.h"
#include "stdlib.h"
#include "string.h"
#include "stddef.h"
#include "dirent.h"
#include "sys/stat.h"

#define PAIRS 50
#define MAX_FILES 1001
#define DEST_SIZE 50
#define CAP 1000

extern int pair_cnt,nof;
extern bool stop_search;

struct PAIR{
    char exp[50];
    char flag[50];
};

struct FOLDER{
    char **file_name;
    size_t capasity;
    size_t count;
};

//function declaration :

void nameExpression(struct FOLDER *file,char flag[50],char *dest,int wildcard,bool frnt,bool bck);

bool size_check(struct FOLDER *file);

void print_result(struct FOLDER *file);
//end of func declarations :

#endif
