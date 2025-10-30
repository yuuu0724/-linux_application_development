#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
int main(int argc, char const *argv[])
{
    char *name = "father";
    printf(" I am %s, number %d, now on the first floor\n",name,getpid());
    __pid_t pid = fork();
    if(pid < 0)
    {
        perror("fork");
    }
    else if(pid == 0)//child process
    {
        char *child_name = "child";
        char *argvs[]={"/home/dy/Linux_App/Process/execve/ecec",child_name,NULL};
        char *env[]={NULL};
        int ret = execve(argvs[0],argvs,env);
        if(ret ==-1)
        {
            return 1;
        }//如果成功执行了execve函数，则该函数后面的代码都不会执行
    }
    else
    {
        sleep(1);
     printf(" I am %s, number %d. After send child to second floor,I am now still on the first floor\n",name,getpid());
    }

    return 0;
}
