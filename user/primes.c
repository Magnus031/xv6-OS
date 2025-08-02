#include "kernel/types.h"
#include "kernel/stat.h"

#include "user/user.h"


void sieve_process(int fd);

/**
 * This function is used to implement for the prime number printing from 2 to 35
*/
int 
main(int argc, char *argv[]){
    if(argc != 1){
        fprintf(2,"[ERROR]Primes the arguments are too many\n");
    }
    // The input pipe;
    // p_left[0] -> read;
    // p_left[1] -> write;
    int p_left[2];
    if(pipe(p_left)<0){
        fprintf(2,"The pipe generation failed\n");
        exit(1);
    }
    // 我们这个父进程是用来传输数据的 2-35
    int pid = fork();
    if(pid<0){
        fprintf(2,"Generate for the subprocess failed\n");
        close(p_left[0]);
        close(p_left[1]);
        exit(1);
    }else if(pid>0){
        // The main process for input the prime number to the pipes;
        close(p_left[0]);
        for(int i=2;i<=35;i++){
            write(p_left[1],&i,sizeof(int));
        }
        // waiting for all the subprocesses;
        close(p_left[1]);
        wait(0);
        exit(0);
    }else{
        // The pid == 0; -> subprocess;
        // close for the wirte pipe to the main process;
        close(p_left[1]);
        sieve_process(p_left[0]);
        exit(0);
    }
    return 0;
}

void sieve_process(int fd){
    // recursivly deal with the pipe;
    int my_prime;
    int p_right[2];
    int num; 
    int right_fd = -1;

    // read the prime number from the pipe;
    int read_bytes = read(fd,&my_prime,sizeof(my_prime));
    fprintf(1,"prime %d\n",my_prime);
    // 从管道里读到了 num;
    if(read_bytes == 0){
        // 读完了
        close(fd);
        return ;
    }else if(read_bytes<0){
        fprintf(2,"[ERROR]Read from the pipe failed\n");
        exit(1);
    }
    // fprintf(1,"[DEBUG] Before enter the while loop\n");
    // 接下来开始 while 循环开始持续的读入;
    while((read_bytes = read(fd,&num,sizeof(num)))>0){
        // fprintf(1,"[DEBUG] enter the while loop %d sizeof(num) : %d\n",read_bytes,sizeof(num));
        // 读入的数字是 num;
        if(read_bytes <=0){
            break;
        }
        if(num%my_prime!=0){
            // 是素数，所以我们就新开一个 process 并且往其中传入 num;
            // fprintf(1,"[DEBUG] %d out\n",num);
            if(right_fd == -1){
                // 从来没有开过 pipe;
                // fprintf(1,"[DEBUG] my_prime: %d, num: %d in %d\n",my_prime,num,right_fd);
                if(pipe(p_right)<0){
                    fprintf(2,"[ERROR]Pipe generation failed\n");
                    exit(1);
                }
                // 先开了一个 pipe;
                int pid = fork();
                // fprintf(1,"[DEBUG] my_prime: %d, num: %d in %d SUCCESS FORK\n",my_prime,num,right_fd);
                if(pid < 0){
                    fprintf(2,"[ERROR]Fork failed\n");
                    exit(1);
                }else if(pid > 0){
                    // parent process;
                    close(p_right[0]);
                    right_fd = p_right[1]; 
                    write(right_fd,&num,sizeof(int));
                }else{
                    // child process;
                    close(fd);
                    close(p_right[1]);
                    sieve_process(p_right[0]);
                    exit(0);
                }
            }else{
                // 直接往右边的 pipe 里写入;
                // fprintf(1,"[DEBUG] my_prime: %d, num: %d in %d\n",my_prime,num,right_fd);
                write(right_fd,&num,sizeof(int));
            }
        }
    }
    // 读完了;
    //wait(0);
    close(fd);
    if(right_fd != -1){
        close(right_fd);
    }
    wait(0);
    exit(0);
}