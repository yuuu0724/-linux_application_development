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
/*int fgetc (FILE *__stream);
return :成功则读到的字节，失败则EOF
*/
    char getc = fgetc(ioFile);
    while(getc!=EOF){
         printf("%c",getc);
        getc = fgetc(ioFile);
    }
    printf("\n");
    fclose(ioFile);
    return 0;
}
