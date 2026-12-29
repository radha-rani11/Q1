###Exp-2
## Programs Using Unix Operating system 
```bash

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

void print_permissions(mode_t mode)
{
    printf("Permissions: ");
    printf("%c%c%c%c%c%c%c%c%c\n",
        (mode & S_IRUSR) ? 'r' : '-',
        (mode & S_IWUSR) ? 'w' : '-',
        (mode & S_IXUSR) ? 'x' : '-',
        (mode & S_IRGRP) ? 'r' : '-',
        (mode & S_IWGRP) ? 'w' : '-',
        (mode & S_IXGRP) ? 'x' : '-',
        (mode & S_IROTH) ? 'r' : '-',
        (mode & S_IWOTH) ? 'w' : '-',
        (mode & S_IXOTH) ? 'x' : '-');
}

void list_directory(const char *path)
{
    DIR *dir;
    struct dirent *entry;

    dir = opendir(path);

    if (dir == NULL)
    {
        perror("opendir failed");
        return;
    }

    printf("\nFiles in directory %s:\n", path);

    while ((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);
}

int main()
{
    pid_t pid;
    int status;
    struct stat file_info;
    int fd;

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0)
    {
        printf("Child Process ID: %d\n", getpid());
        printf("Child lists directory contents:\n");

        execlp("ls", "ls", NULL);

        perror("exec failed");
        exit(1);
    }
    else
    {
        printf("Parent Process ID: %d\n", getpid());

        wait(&status);

        if (WIFEXITED(status))
        {
            printf("Child exited with status: %d\n",
                   WEXITSTATUS(status));
        }

        if (stat("example.txt", &file_info) == 0)
        {
            printf("\nFile exists: example.txt\n");
            printf("File size: %ld bytes\n",
                   (long)file_info.st_size);
            print_permissions(file_info.st_mode);
        }
        else
        {
            perror("stat failed");
        }

        list_directory("..");

        fd = open("testfile.txt",
                  O_WRONLY | O_CREAT | O_TRUNC, 0644);

        if (fd < 0)
        {
            perror("open failed");
            exit(1);
        }

        write(fd, "Hello, this is a test file!",
              26);

        close(fd);

        printf("\nFile created and written successfully.\n");

        exit(0);
    }

    return 0;
}
```
![Output](images/Unixx.png)
