#include "mini_find.h"


bool stop_search=false;


void nameExpression(struct FOLDER *file,char flag[50],char *dest,int wildcard,bool frnt,bool bck){

    DIR* dir=opendir(dest);

    if(dir == NULL){
        perror("Opendir");
        return ;
    }


    //initialized the stat structure;

    struct stat info;
    
    if(wildcard == 0 && (!frnt) && (!bck)){
        
        //check whether capasity is less than the no of files addes to the file.file_name ;

        if(size_check(file)){
            // If the flag doesnot contain the '*' wildcard;

            struct dirent *file_read=readdir(dir);

            while(file_read != NULL){
                if(strcmp(file_read->d_name,".") == 0 || strcmp(file_read->d_name,"..")==0){
                    file_read=readdir(dir);
                    continue;
                }
                char *path= malloc(2 + strlen(dest) + strlen(file_read->d_name));
                if(path == NULL){
                    perror("malloc");
                    closedir(dir);
                    return;
                }
                sprintf(path,"%s/%s",dest,file_read->d_name);
                int res=stat(path,&info);

                if(res == 0 && S_ISDIR(info.st_mode)){
                    nameExpression(file,flag,path,wildcard,frnt,bck);
                    if(stop_search){
                        free(path);
                        closedir(dir);
                        return;
                    }
                }

                if(strcmp(flag,file_read->d_name) == 0){
                
                    if(nof >= 1001){
                        printf("\n __::__ ERROR : SORRY SYSTEM CRASHED BUDDY ___::___\n --------------------------------------------------- \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ---------------------------------------------------\n\n\n");
                        stop_search=true;
                        closedir(dir);
                        free(path);
                        return;
                    }
                    
                    else{
                        file->file_name[file->count]=strdup(path);

                        if(file->file_name[file->count] == NULL){
                            stop_search=true;
                            closedir(dir);
                            free(path);
                            return;
                        }
                        file->count++;
                    }
                }
                free(path);
                file_read=readdir(dir);
            }
        }else{
            return;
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
            char *path= malloc(2 + strlen(dest) + strlen(file_read->d_name));
            if(path == NULL){
                perror("malloc");
                closedir(dir);
                return;
            }
            sprintf(path,"%s/%s",dest,file_read->d_name);
            int res=stat(path,&info);
                
            if(res == 0 && S_ISDIR(info.st_mode)){
                nameExpression(file_name,flag,path,wildcard,frnt,bck);
                if(stop_search){
                    free(path);
                    closedir(dir);
                    return;
                }
            }
            if(nof >= 1001){
                printf("\n __::__ ERROR : SORRY SYSTEM CRASHED BUDDY ___::___\n --------------------------------------------------- \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ---------------------------------------------------\n\n\n");
                stop_search=true;
                closedir(dir);
                free(path);
                return;
            }else{
            strcpy(file_name[nof++],path);
            free(path);
            file_read=readdir(dir);
            }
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

                char *path= malloc(2 + strlen(dest) + strlen(file_read->d_name));
                if(path == NULL){
                    perror("malloc");
                    closedir(dir);
                    return;
                }
                sprintf(path,"%s/%s",dest,file_read->d_name);
                int res=stat(path,&info);
                    
                if(res == 0 && S_ISDIR(info.st_mode)){
                    nameExpression(file_name,flag,path,wildcard,frnt,bck);
                    if(stop_search){
                        free(path);
                        closedir(dir);
                        return;
                    }
                }
                
                //check the size of the filename with reqstr
                if(strlen(reqstr) > strlen(file_read->d_name)){
                    file_read=readdir(dir);
                    free(path);
                    continue;
                }
 

                if(strlen(file_read->d_name) >= len_reqstr && strncmp(file_read->d_name + strlen(file_read->d_name) - len_reqstr,reqstr,len_reqstr) == 0){
                    
                if(nof >= 1001){
                    printf("\n __::__ ERROR : SORRY SYSTEM CRASHED BUDDY ___::___\n --------------------------------------------------- \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ---------------------------------------------------\n\n\n");
                    stop_search=true;
                    closedir(dir);
                    free(path);
                    return;
                }else{
                    strcpy(file_name[nof],file_read->d_name);
                    nof++;
                    }
                }
                free(path);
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
                char *path= malloc(2 + strlen(dest) + strlen(file_read->d_name));
                if(path == NULL){
                    perror("malloc");
                    closedir(dir);
                    return;
                }
                sprintf(path,"%s/%s",dest,file_read->d_name);
                int res=stat(path,&info);
                    
                if(res == 0 && S_ISDIR(info.st_mode)){
                    nameExpression(file_name,flag,path,wildcard,frnt,bck);
                    if(stop_search){
                        free(path);
                        closedir(dir);
                        return;
                    }
                }
                

                if(strlen(reqstr) > strlen(file_read->d_name)){
                    file_read=readdir(dir);
                    free(path);
                    continue;
                }

                if(strncmp(file_read->d_name,reqstr,len_reqstr) == 0){
                    
                    if(nof >= 1001){
                        printf("\n __::__ ERROR : SORRY SYSTEM CRASHED BUDDY ___::___\n --------------------------------------------------- \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ---------------------------------------------------\n\n\n");
                        stop_search=true;
                        closedir(dir);
                        free(path);
                        return;
                    }else{
                        strcpy(file_name[nof],file_read->d_name);
                        nof++;
                    }
                }
                free(path);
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

                char *path= malloc(2 + strlen(dest) + strlen(file_read->d_name));
                if(path == NULL){
                    perror("malloc");
                    closedir(dir);
                    return;
                }
                sprintf(path,"%s/%s",dest,file_read->d_name);
                int res=stat(path,&info);
                    
                if(res == 0 && S_ISDIR(info.st_mode)){
                    nameExpression(file_name,flag,path,wildcard,frnt,bck);
                    if(stop_search){
                        free(path);
                        closedir(dir);
                        return;
                    }
                }
                free(path);
                if(len_reqstr > strlen(file_read->d_name)){
                    file_read=readdir(dir);
                    free(path);
                    continue;
                }

                for(size_t y=0;y<=strlen(file_read->d_name)-len_reqstr;y++){
                    if(strncmp(file_read->d_name + y,reqstr,len_reqstr)==0){
                        if(nof  < 1001){
                            strcpy(file_name[nof],file_read->d_name);
                            nof++;
                        }else{
                            
                            printf("\n __::__ ERROR : SORRY SYSTEM CRASHED BUDDY ___::___\n --------------------------------------------------- \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ||||||||||||||||||||||||||||||||||||||||||||||||||||||||| \n ---------------------------------------------------\n\n\n");
                            stop_search=true;
                            closedir(dir);
                            free(path);
                            return;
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