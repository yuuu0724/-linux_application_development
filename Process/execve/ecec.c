#include <stdio.h>
#include <errno.h>
#include <unistd.h>
int main(int argc, char const *argv[])
{
    if(argc < 2)
    {
        perror("exec");
    }
    printf("I am %s, number %d, father pid: %d,now on the second floor\n",argv[1],getpid(),getppid());

    return 0;
}
