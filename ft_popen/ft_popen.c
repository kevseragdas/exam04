#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>

int ft_popen(const char *file, char *const argv[], char type)
{
    int     fd[2];
    pid_t   pid;
    int x = 0;

    if (!file || !argv || !argv[0] || (type != 'r' && type != 'w') || pipe(fd) < 0)
        return -1;

    pid = fork();
    if (pid < 0)
        return (close(fd[0]), close(fd[1]), -1);

    if (pid == 0)
    {
        if (type == 'r')
            x = dup2(fd[1], STDOUT_FILENO);
        else
            x = dup2(fd[0], STDIN_FILENO);
        
        close(fd[0]);
        close(fd[1]);
        if(x == -1)
            exit(1);

        execvp(file, argv);
        exit(1);
    }

    if (type == 'r')
        return(close(fd[1]), fd[0]);
    else
        return (close(fd[0]), fd[1]);
}