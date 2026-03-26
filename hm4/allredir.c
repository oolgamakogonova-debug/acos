#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s command infile outfile\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    const char *cmd = argv[1];
    const char *infile = argv[2];
    const char *outfile = argv[3];
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) {
        int fd_in = open(infile, O_RDONLY);
        if (fd_in < 0) {
            perror("open infile");
            exit(EXIT_FAILURE);
        }
        if (dup2(fd_in, STDIN_FILENO) < 0) {
            perror("dup2 infile");
            exit(EXIT_FAILURE);
        }
        close(fd_in);
        int fd_out = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd_out < 0) {
            perror("open outfile");
            exit(EXIT_FAILURE);
        }
        if (dup2(fd_out, STDOUT_FILENO) < 0) {
            perror("dup2 outfile");
            exit(EXIT_FAILURE);
        }
        close(fd_out);
        execlp(cmd, cmd, (char *)NULL);
        perror("execlp");
        exit(EXIT_FAILURE);
    } else {
        int status;
        if (waitpid(pid, &status, 0) < 0) {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }
        if (WIFEXITED(status))
            printf("Exit status: %d\n", WEXITSTATUS(status));
        else
            printf("Process terminated abnormally\n");
    }
    return EXIT_SUCCESS;
}
