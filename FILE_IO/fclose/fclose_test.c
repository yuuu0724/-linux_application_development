#include <stdio.h>
int main(int argc, char const *argv[])
{
    /*FILE *fopen (const char *__restrict __filename,
		    const char *__restrict __modes) __wur;
            char *__restrict __modes:
            （1）r：只读，没有文件报错
            （2）w：只写，存在文件则清空文件，如果不存在则创建新文件
            （3）a: 追加写，如果存在文件则追加写文件，如果不存在则创建
            （4）r+：读写模式，文件不存在则报错，写入时从头开始写
            （5）w+：读写模式，存在文件则清空文件开始写，不存在则创建
            （6）a+：读追加写模式，如果存在文件则追加写文件，如果不存在则创建

            */
    char *filename="/home/dy/Linux_App/FILE_IO/IO_Test.txt";
    FILE * ioFile = fopen(filename,"w");
    if(ioFile == NULL){
        printf("failed\n");
    }else{
        printf("success\n");
    }
    /*return:成功返回0，失败返回EOF（负数），通常情况下会直接报错*/
    fclose(ioFile);
    return 0;
}

