#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char const *argv[])
{
    printf("The father process %d is running\n",getpid());
/* __pid_t fork (void)
    无传入参数
    return: -1 错误
             子进程中返回 0
             父进程中返回子进程的pid
    */
    int pid =fork();
    //fork之后，所有的代码都会在子进程和父进程中各执行一次
    if(pid<0)
    {
        printf("fork error\n");
    }
    else if(pid!=0)
    {
        printf("The father process  %d is running \n",pid);//父进程执行时返回子进程pid
    }
    else
    {
        printf("The child process %d is running\n",pid);//子进程执行时返回0
    }
    return 0;
}
