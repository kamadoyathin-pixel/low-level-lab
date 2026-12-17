#include "mini_find.h"

void nameExpression(char file_name[1001][256],char flag[50],char dest[20],int wildcard,bool frnt,bool bck){

    DIR* dir=opendir(dest);

    if(dir == NULL){
        perror("Opendir");
        return ;
    }

    
    if(wildcard == 0 && (!frnt) && (!bck)){
        // If the flag doesnot contain the '*' wildcard;

        struct dirent *file_read=readdir(dir);

        while(file_read != NULL){
            if(strcmp(file_read->d_name,".") == 0 || strcmp(file_read->d_name,"..")==0){
                file_read=readdir(dir);
                continue;
            }
            if(strcmp(flag,file_read->d_name) == 0){
               
                if(nof >= 1001){
                    printf("File Limit exceeds");
                    break;
                }else{
                    strcpy(file_name[nof],file_read->d_name);
                    nof++;
                }
            }
            file_read=readdir(dir);
        }

    }
    else if(wildcard == 1 && (frnt) && (bck)){

        // If the flag conatin only the wildcard only like "*";

        struct dirent *file_read=readdir(dir);

        while(file_read != NULL){
            if(strcmp(file_read->d_name,".") == 0 || strcmp(file_read->d_name,"..")==0){
                file_read=readdir(dir);
                continue;
            }
            strcpy(file_name[nof++],file_read->d_name);
            file_read=readdir(dir);
        }

    }
    else{
        // If the flag contain the wildcard '*';

        char reqstr[50]="";
       
        size_t len_reqstr=strlen(reqstr);

        // Condition "*exe" -> main.exe || find.exe

        if(frnt && (!bck)){
            for(size_t z=1;z<strlen(flag);z++){
                reqstr[len_reqstr]=flag[z];
                len_reqstr++;
            }
            reqstr[len_reqstr]='\0';

            struct dirent *file_read= readdir(dir);
            while(file_read != NULL){
                if(strcmp(file_read->d_name,".") == 0 || strcmp(file_read->d_name,"..")==0){
                    file_read=readdir(dir);
                    continue;
                }
                //check the size of the filename with reqstr
                if(strlen(reqstr) > strlen(file_read->d_name)){
                    file_read=readdir(dir);
                    continue;
                }
 

                if(strlen(file_read->d_name) >= len_reqstr && strncmp(file_read->d_name + strlen(file_read->d_name) - len_reqstr,reqstr,len_reqstr) == 0){
                    
                    if(nof >= 1001){
                        printf("File limit exceeds:");
                    }else{
                        strcpy(file_name[nof],file_read->d_name);
                        nof++;
                    }
                }

                file_read=readdir(dir);
            }

        }else if((!frnt) && bck){

            //Condition "man*" -> manifest.c || maninTest.txt 

            for(size_t z=0;z<strlen(flag)-1;z++){
                reqstr[len_reqstr] = flag[z];
                len_reqstr++;
            }
            reqstr[len_reqstr]='\0';

            struct dirent *file_read=readdir(dir);


            while(file_read != NULL){
                if(strcmp(file_read->d_name,".") == 0 || strcmp(file_read->d_name,"..")==0){
                    file_read=readdir(dir);
                    continue;
                }

                if(strlen(reqstr) > strlen(file_read->d_name)){
                    file_read=readdir(dir);
                    continue;
                }

                if(strncmp(file_read->d_name,reqstr,len_reqstr) == 0){
                    
                    if(nof  < 1001){
                        strcpy(file_name[nof],file_read->d_name);
                        nof++;
                    }else{
                        printf("File limit exceeds");
                    }
                }

                file_read=readdir(dir);
            }
        }else if(frnt && bck){

            //Condition "*you*" -> beyoume.cpp || fuyourahh.sh

            for(size_t z=1;z<strlen(flag)-1;z++){
                reqstr[len_reqstr++]=flag[z];
            }
            reqstr[len_reqstr]='\0';

            struct dirent *file_read=readdir(dir);

            while(file_read != NULL){

                if(strcmp(file_read->d_name,".") == 0 || strcmp(file_read->d_name,"..")==0){
                    file_read=readdir(dir);
                    continue;
                }
                if(len_reqstr > strlen(file_read->d_name)){
                    file_read=readdir(dir);
                    continue;
                }

                for(size_t y=0;y<=strlen(file_read->d_name)-len_reqstr;y++){
                    if(strncmp(file_read->d_name + y,reqstr,len_reqstr)==0){
                        if(nof  < 1001){
                            strcpy(file_name[nof],file_read->d_name);
                            nof++;
                        }else{
                            printf("File Limit exceeds");
                        }
                        break;
                    }
                }
                file_read=readdir(dir);
                
            }
        }
        
    }

    closedir(dir);
}