// check for if alredy defied

#ifndef MINI_FIND_H
#define MINI_FIND_H

// main

#include "stdio.h"
#include "stdbool.h"
#include "string.h"
#include "stddef.h"
#include "dirent.h"

#define PAIRS 50
#define MAX_FILES 1001

extern int pair_cnt,nof;

struct PAIR{
    char exp[50];
    char flag[50];
};

//function declaration :

void nameExpression(char file_name[1001][256],char flag[50],char dest[20],int wildcard,bool frnt,bool bck);


//end of func declarations :

#endif
