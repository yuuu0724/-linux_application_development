#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
int main(int argc, char const *argv[])
{
    int fd;
    char *pipe_path = "/home/dy/Linux_App/Process/fifo/myfifo";
    if(mkfifo(pipe_path,0664) != 0)
    {
        if(errno != 17)
        {
            exit(EXIT_FAILURE);
        }
    }
    fd = open(pipe_path,O_WRONLY);
    if(fd == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }
    
    char buf[100];
    ssize_t read_num;
    //读取控制台数据写入管道
    while((read_num = read(STDIN_FILENO,buf,100)) > 0)
    {
        write(fd,buf,read_num);
    }
    if(read_num < 0)
    {
        perror("read");
        close(fd);
        exit(EXIT_FAILURE);
    }
    printf("write success!\n");
    close(fd);

    //释放管道
   if(unlink(pipe_path) == -1)
   {
    printf("release error\n");
   }
    return 0;
}
