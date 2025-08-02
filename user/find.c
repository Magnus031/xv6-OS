#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

// 获取到文件名的函数;
char*
fmt(char* path){
    // ./b -> b;
    // fprintf(1,"[DEBUG]fmt pathname : %s\n",path);

    char *p;
    for(p = path+strlen(path); p >= path && *p != '/'; p--);
    p++;

    // fprintf(1,"[DEBUG]fmt filename : %s\n",p);

    return p;
}


void
find(char *path, char* filename){
    // *p used to point to the last character;
    char buf[512], *p;
    int fd;
    // 目录情况;
    struct dirent de;
    // 文件状态
    struct stat st;
    // fprintf(1,"[DEBUG]We have enter the find step1\n");
    if((fd = open(path,O_RDONLY))<0){
        fprintf(2,"find: cannot open %s\n",path);
        return;
    }

    // fprintf(1,"[DEBUG]We have enter the find step2\n");

    // fd -> 当前的目录情况;
    if(fstat(fd,&st)<0){
        fprintf(2,"find: cannot stat %s\n",path);
        close(fd);
        return;
    }

    // fprintf(1,"[DEBUG]We have enter the find step3\n");
    switch(st.type){
        case T_DEVICE:
        case T_FILE:
            // 如果是单文件
            // fprintf(1,"[DEBUG] it is a file path name : %s\n",path);
            char* name = fmt(path);
            if(strcmp(name,filename)==0){
                // 如果是文件名相同;
                // fprintf(1,"[DEBUG] it is a file path name for print: %s\n",path);
                printf("%s\n",fmt(path));
            }
            break;
        case T_DIR:
            // 如果是目录，那么就继续的递归;
            // 文件名过长;
            if(strlen(path)+1+DIRSIZ+1>sizeof buf){
                printf("[ERROR]find: path too long\n");
                break;
            }

            strcpy(buf,path);
            // 比如 此时 buf -> a/b
            p = buf + strlen(buf);
            // 变成了 a/b/ p指向这个 a/b 的最后一个字符;
            *p++ = '/';

            while(read(fd,&de,sizeof(de))==sizeof(de)){
                // 遍历整个目录，继续寻找;
                // inum == 0 说明这个目录是空的;
                if(de.inum==0)
                    continue;
                // 禁止递归 . 和 ..
                if(strcmp(de.name,".")==0 || strcmp(de.name,"..")==0)
                    continue;
                // fprintf(1,"[DEBUG] de.name : %s\n",de.name);
                memmove(p,de.name,strlen(de.name));
                p[strlen(de.name)] = 0;

                // fprintf(1,"[DEBUG]find: buf : %s\n",buf);

                // 目录打不开x
                if(stat(buf,&st)<0){
                    printf("find: cannot stat %s\n",buf);
                    continue;
                }
                // 如果是目录就继续递归，如果是文件，就判断文件名;
                if(st.type == T_FILE){
                    // 如果是文件;
                    // 直接判断文件名;
                    char temp[512];
                    strcpy(temp,buf);
                    if(strcmp(fmt(temp),filename)==0){
                        printf("%s\n",buf);
                    }
                }else if(st.type == T_DIR){
                    // 如果是目录;
                    // 继续递归;
                    find(buf,filename);
                }
            }
            break;
    }
    close(fd);

}


int main(int argc, char *argv[]){
    // The main function to finish the find function;
    if(argc != 3){
        fprintf(2,"[ERROR]Find the arguments are too many\n");
        exit(1);
    }
    // fprintf(1,"[DEBUG]We have enter the main\n");

    find(argv[1],argv[2]);

    exit(0);
}