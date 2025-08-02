// kernel part 
#include "kernel/types.h"
#include "kernel/stat.h"
// user part
#include "user/user.h"

int main(int argc, char *argv[]){
    // 判断传入参数的个数;
    if(argc == 1){
        fprintf(2,"[ERROR]sleep: You should pass an integer\n");
        exit(1);
    }else if(argc>2){
        fprintf(2,"[ERROR]sleep: You have passed too many integers\n");
        exit(1);
    }

    // 调用system call;(其实这里没有特殊处理，如果不是数字，atoi会返回0)
    int tick = atoi(argv[1]);
    sleep(tick);
    exit(0);
}