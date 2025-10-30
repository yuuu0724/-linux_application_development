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
    char *mq_name = "/producer-consumer";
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
    char read_buf[100];
    char eof = EOF;
    struct timespec time_info;
    while (1)
    {
        memset(read_buf,0,100);
        clock_gettime(0,&time_info);
        time_info.tv_sec +=15;
        
        if(mq_timedreceive(mqdes,read_buf,100,NULL,&time_info) == -1)
        {
            perror("read");
        }
        if(read_buf[0] == EOF)
        {
            printf("接收到结束信息，准备退出...\n");
            break;
        }
        else
        {
            printf("接收的消息队列数据：%s\n",read_buf);
        }
    }
    close(mqdes);
    mq_unlink(mq_name);
    return 0;
}
