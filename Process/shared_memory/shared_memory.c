#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>

int main(int argc, char const *argv[])
{
    char *share;
    char shm_name[100]={0};
    sprintf(shm_name,"/path%d",getpid());
    //1.创建共享内存对象
    int fd = shm_open(shm_name,O_RDWR | O_CREAT,0664);
    if(fd < 0)
    {
        perror("shm_open");
        exit(EXIT_FAILURE);
    }
    //2.设置共享内存对象大小
   ftruncate(fd,1024);

   //3.内存映射
    share = mmap(NULL,1024,PROT_READ | PROT_WRITE,MAP_SHARED,fd,0);
    if(share == MAP_FAILED)
    {
        perror("mmap");
        exit(EXIT_FAILURE);
    }
    //映射完成后关闭fd连接，并不是释放
    close(fd);

    //4.使用内存映射实现进程间通信
    pid_t cpid = fork();
    if(cpid < 0)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if(cpid == 0)
    {
        strcpy(share,"hello\n");
        printf("child send\n");  
    }else{
        waitpid(cpid,NULL,0);
        printf("father recv :%s",share);
    }
    //5.释放映射区
    if(munmap(share,1024)==-1)
    {
        perror("munmap");
        exit(EXIT_FAILURE);
    }
    //释放共享内存对象
    shm_unlink(shm_name);
    return 0;
}
