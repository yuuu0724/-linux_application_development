#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
int main(int argc, char const *argv[])
{
    /*子进程没有打开文件也能写入文件是因为fork时子进程会复制父进程的所有资源*/
    int fd = open("fork_fd.txt",O_CREAT | O_RDWR | O_APPEND,0644);
    if(fd == -1 )
    {
        perror("open");
    }
    char buffer[100];
    __pid_t pid =fork();
    if(pid<0)
    {
        printf("fork error\n");
    }
    else if(pid!=0)
    {
        sleep(1);
        strcpy(buffer,"this is writen by father process\n");
        printf("The father process  %d is running \n",pid);//父进程执行时返回子进程pid
    }
    else
    {
        strcpy(buffer,"this is writen by child process\n");
        printf("The child process %d is running\n",pid);//子进程执行时返回0
    }


    write(fd,buffer,strlen(buffer));
    if(pid!=0)
    {
        printf("The father process has written \n");//父进程执行时返回子进程pid
    }
    else
    {
        printf("The child process has written\n");//子进程执行时返回0
    }

    close(fd);

    return 0;
}
