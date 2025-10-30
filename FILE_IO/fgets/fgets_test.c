#include <stdio.h>

int main(int argc, char const *argv[])
{
    char *filename="/home/dy/Linux_App/FILE_IO/IO_Test.txt";
    FILE * ioFile = fopen(filename,"r");
    if(ioFile == NULL){
        printf("failed\n");
    }else{
        printf("success\n");
    }
/*char fgets (char *__restrict __s, int __n, FILE *__restrict __stream)
    char *__restrict __s:接收读取到的字符串
    int __n:需要接收数据的长度
    return:成功返回字符串，失败返回EOF
    一次只读一行
*/
char buffer[100];
int len;
    while(fgets(buffer,sizeof(buffer),ioFile)){
        printf("%s\n",buffer);
    }

    //  fgets(buffer,sizeof(buffer),ioFile);
    //  printf("%s\n",buffer);
    
    fclose(ioFile);
    return 0;
}
