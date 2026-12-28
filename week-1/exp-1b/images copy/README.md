### Simulation on Unix commands
##cp
``````
#include <stdio.h>

int main()
{
    FILE *fp1, *fp2;
    char ch, source[50], destination[50];

    printf("Enter source file name: ");
    scanf("%s", source);

    printf("Enter destination file name: ");
    scanf("%s", destination);

    fp1 = fopen(source, "r");
    fp2 = fopen(destination, "w");

    if (fp1 == NULL || fp2 == NULL)
    {
        printf("File opening error");
        return 1;
    }

    while ((ch = fgetc(fp1)) != EOF)
    {
        fputc(ch, fp2);
    }

    printf("File copied successfully");

    fclose(fp1);
    fclose(fp2);

    return 0;
}
``````
!(Output)[cp.png]

## ls
``````
#include <stdio.h>
#include <dirent.h>

int main()
{
    DIR *dir;
    struct dirent *entry;

    dir = opendir(".");

    if (dir == NULL)
    {
        printf("Unable to open directory");
        return 1;
    }

    printf("Files in current directory:\n");

    while ((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);

    return 0;
}
``````
!(Output)[ls.png]

## grep
``````
#include <stdio.h>
#include <string.h>

int main()
{
    FILE *fp;
    char filename[50], word[50], line[200];

    printf("Enter file name: ");
    scanf("%s", filename);

    printf("Enter word to search: ");
    scanf("%s", word);

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("File not found");
        return 1;
    }

    printf("Matching lines are:\n");

    while (fgets(line, sizeof(line), fp))
    {
        if (strstr(line, word) != NULL)
        {
            printf("%s", line);
        }
    }

    fclose(fp);

    return 0;
}
``````
!(Output)[grep.png]