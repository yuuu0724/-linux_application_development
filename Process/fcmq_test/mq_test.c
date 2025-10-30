#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char const *argv[])
{
    //创建消息队列
    char *mq_name = "/mq";
    struct mq_attr attr;

    attr.mq_maxmsg = 10;
    attr.mq_msgsize = 100;

    attr.mq_curmsgs = 0;
    attr.mq_flags = 0;

    mqd_t  mqdes = mq_open(mq_name,O_RDWR | O_CREAT,0644,&attr);
    if(mqdes == (mqd_t)-1)
    {
        perror("mq_open");
        exit(EXIT_FAILURE);
    }

    //创建父子进程
    pid_t pids = fork();
    if(pids < 0)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if(pids == 0)
    {
        char read_buf[100];
        struct timespec time_info;
        for(size_t i=0;i<10;i++)
        {
            memset(read_buf,0,100);
            clock_gettime(0,&time_info);
            time_info.tv_sec +=5;
            if(mq_timedreceive(mqdes,read_buf,100,NULL,&time_info)==-1)
            {
                perror("read mq");
            }
            printf("child read:%s\n",read_buf);
        }
        //recv
    }else{
        char send_buf[100];
        struct timespec time_info;
        for(size_t i=0; i<10; i++)
        {
            memset(send_buf,0,100);
            sprintf(send_buf,"father send %d times\n",i+1);
            //获取当前时间
            clock_gettime(0,&time_info);
            time_info.tv_sec +=5;
            //发送消息
            if(mq_timedsend(mqdes,send_buf,strlen(send_buf),0,&time_info) == -1)
            {
                perror("mq_timesend");
            }
            sleep(1);//防止发太快
            printf("father send:%s\n",send_buf);
        }
    }

    //释放消息队列的引用
    close(mqdes);
    if(pids > 0)
    {
        mq_unlink(mq_name);
    }
    return 0;
}
