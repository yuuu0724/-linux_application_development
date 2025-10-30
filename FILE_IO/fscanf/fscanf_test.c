#include <stdio.h>

int main(int argc, char const *argv[])
{
    char *filename="user.txt";
    FILE * ioFile = fopen(filename,"r");
    if(ioFile == NULL){
        printf("failed\n");
    }else{
        printf("success\n");
    }
/*int fscanf (FILE *__restrict __stream,
		   const char *__restrict __format, ...);
const char *__restrict __format:带有格式化的字符串（固定格式接收）
...可变参数：填写格式化的字符串（接收数据提前声明的变量）
return：成功则返回参数个数，失败返回0，报错返回EOF
*/
char name[50];
int age;
char gf[50];
int fd_scanf;
while(fd_scanf != EOF)
{
    fd_scanf = fscanf(ioFile,"%s %d %s\n",name,&age,gf);
    if(fd_scanf > 0 ){
        printf("%s在%d岁时爱上了%s\n",name,age,gf);
    }
    
   printf("匹配到的参数有%d个\n",fd_scanf);
}

    fclose(ioFile);
    return 0;
}
