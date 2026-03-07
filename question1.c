#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
    DIR *folder;
    struct dirent *file;

    char ignore[50][20];
    int count = 0;

    char type[20];
    char oldPath[200];
    char newPath[200];

    FILE *fp = fopen(argv[2], "r");

    while(fscanf(fp,"%s",ignore[count]) != EOF)
        count++;

    fclose(fp);

    folder = opendir(argv[1]);

    while((file = readdir(folder)) != NULL)
    {
        char *dot = strrchr(file->d_name,'.');

        if(dot != NULL)
        {
            strcpy(type, dot + 1);

            int skip = 0;

            for(int i=0;i<count;i++)
            {
                if(strcmp(type,ignore[i])==0)
                    skip = 1;
            }

            if(skip == 1)
                continue;

            mkdir(type,0777);

            sprintf(oldPath,"%s/%s",argv[1],file->d_name);
            sprintf(newPath,"%s/%s/%s",argv[1],type,file->d_name);

            rename(oldPath,newPath);
        }
    }

    closedir(folder);

    return 0;
}
