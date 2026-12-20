
#include "mini_find.h"

int pair_cnt = 0,nof=0;

int main(int argc, char *argv[]){
/*
    Just develope the stuffs required to -name expression and exception handeling.
*/

//Edge case checking for input contain only filename withiout expression and flag;


if(argc <= 1){
    printf("Error: Enter correct expression or try -h/-help to learn");
    return 1;
}

/*
struct definition for FOLDER as to store the resultion file name
dynamically using malloc and reallloc;
*/
struct FOLDER file= {
    .file_name=malloc(CAP * sizeof(char *)),
    .capasity=CAP,
    .count=0
};

if(file.file_name == NULL){
    perror("malloc");
    return -1;
}


/*
Collecting the expression and flag , store it in pair [array of struct];
*/
char *dest=malloc( DEST_SIZE * sizeof(char));
if(dest == NULL){
    perror("malloc");
    return 1;
}

bool flag_dest=false;
struct PAIR pair[10];

    for(int i=1;i<argc;){
        //storing the destinated directory in "dest"
        if(argv[i][0] != '-' && flag_dest == false){
            if(strlen(argv[i]) < DEST_SIZE){
                strcpy(dest,argv[i]);
                flag_dest=true;
            }else{
                printf(" --- Error : Segmentation fault May be occur --- ");
                return 1;
            }
        }
        if(argv[i][0] == '-'){
            if(i+1 >= argc){
                printf("Error : Invalid attributes\n");
                return 1;
            }
            strcpy(pair[pair_cnt].exp,argv[i]);
            strcpy(pair[pair_cnt].flag,argv[i+1]);
            pair_cnt++;
            i+=2;
            //buffer overflow condition
            if(pair_cnt == 49){
                printf("Too many arguments : - Error");
                return 1;
            }
        }else{
            i++;
        }
    }

//Iterate through the PAIR and calling the respective func and store the files data;

bool frnt,bck;
int wildcard;

    for(int i=0;i<pair_cnt;i++){

        // condition for -name expression;

        if(strcmp("-name",pair[i].exp) == 0){
            wildcard=0;
            frnt=false,bck=false;
            
            for(size_t z=0;z<strlen(pair[i].flag);z++){
                if(pair[i].flag[z] == '*'){
                    wildcard=wildcard+1;
                    if(z==0) frnt=true;
                    if(z==strlen(pair[i].flag)-1) bck=true;
                }
            }

            //edge case : If the flag conatin more than 2 wildcard leads to malfunction;

            if(wildcard > 2){
                printf("Error: Invalid wildcards '*' => It should contain atmost 2 '*'\n");
                return 1;
            }

            nameExpression(&file,pair[i].flag,dest,wildcard,frnt,bck);
        }


        // condition for -iname expression

        


    }






    //Output of my result;

    print_result(&file);


    // Unallocating the Dynamic alllocation:
    free(dest); //char *dest;

    return 0;

}