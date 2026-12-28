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