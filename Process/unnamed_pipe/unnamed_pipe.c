#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char const *argv[])
{
    /* 将程序传递进来的第一个命令行参数通过管道传输给子进程 */

    pid_t cpid;
    int pipefd[2];
    char buf;
    if(argc != 2)
    {
        printf("Usage:%s <param>",argv[0]);
        exit(EXIT_FAILURE);
    }
    pipe(pipefd);

    cpid = fork();
    if(cpid < 0)
    {
        perror("fork failed!\n");
        exit(EXIT_FAILURE);
    }
    if(cpid == 0)//child read data
    {
        close(pipefd[1]);
        printf("child number:%d read\n",getpid());
       while(read(pipefd[0],&buf,1) > 0)
       {
            write(STDOUT_FILENO,&buf,1);
       }
       write(STDOUT_FILENO,"\n",1);
        close(pipefd[0]);
        exit(EXIT_SUCCESS);
    }
    else{//father write data
        close(pipefd[0]);
        printf("father number:%d write\n",getpid());
        write(pipefd[1],argv[1],strlen(argv[1]));
        close(pipefd[1]);
        waitpid(cpid,NULL,0);//防止孤儿进程，必须等到子进程结束才能结束父进程
        exit(EXIT_FAILURE);
    }
    return 0;
}
