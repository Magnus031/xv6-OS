#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc,char *argv[]){
    int p[2];
    // one byte for the ping-pong
    char buf[1];
    buf[0] = 'c';
    if(argc!=1){
        fprintf(2,"[ERROR]Ping-Pong the arguments are too many\n");
        exit(1);
    }

    // alloc for the pipe
    // p[0] read
    // p[1] write
    pipe(p);
    int pid = fork();
    if(pid > 0){
        write(p[1],buf,1);
        read(p[0],buf,1);
        fprintf(1,"%d: received pong\n",getpid());
    }else if(pid == 0){
        // child process
        read(p[0],buf,1);
        fprintf(1,"%d: received ping\n",getpid());
        write(p[1],buf,1);
    }else{
        fprintf(2,"[ERROR]Ping-Pong fork failed\n");
        exit(1);
    }
    return 0;
}