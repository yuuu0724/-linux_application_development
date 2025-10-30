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
    char write_buf[100];
    char eof = EOF;
    struct timespec time_info;
    while (1)
    {
        memset(write_buf,0,100);
        ssize_t read_count = read(STDIN_FILENO,write_buf,100);
        clock_gettime(0,&time_info);
        time_info.tv_sec +=5;
        if(read_count == -1)
        {
            perror("read");
        }
        else if(read_count == 0)
        {
            printf("EOF,exit...");
            if(mq_timedsend(mqdes,&eof,1,0,&time_info)==-1)
            {
                perror("qm_send");
            }
            break;
        }
        else
        {
            if(mq_timedsend(mqdes,&write_buf,strlen(write_buf),0,&time_info)==-1)
            {
                perror("qm_send");
            }
            printf("从命令行接收的数据已经发送给消息队列\n");
        }
    }
    close(mqdes);
    
    return 0;
}
