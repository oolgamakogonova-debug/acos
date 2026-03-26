#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s cmd1 cmd2 [args...]\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    int pipefd[2];
    if (pipe(pipefd) < 0) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }
    pid_t p1 = fork();
    if (p1 < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (p1 == 0) {
        close(pipefd[0]);
        if (dup2(pipefd[1], STDOUT_FILENO) < 0) {
            perror("dup2");
            exit(EXIT_FAILURE);
        }
        close(pipefd[1]);
        execlp(argv[1], argv[1], (char *)NULL);
        perror("execlp");
        exit(EXIT_FAILURE);
    }
    pid_t p2 = fork();
    if (p2 < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (p2 == 0) {
        close(pipefd[1]);
        if (dup2(pipefd[0], STDIN_FILENO) < 0) {
            perror("dup2");
            exit(EXIT_FAILURE);
        }
        close(pipefd[0]);
        execvp(argv[2], &argv[2]);
        perror("execvp");
        exit(EXIT_FAILURE);
    }
    close(pipefd[0]);
    close(pipefd[1]);
    int status;
    pid_t w;
    while ((w = wait(&status)) > 0) {
        if (WIFEXITED(status))
            printf("Process %d exited with status %d\n", w, WEXITSTATUS(status));
        else
            printf("Process %d terminated abnormally\n", w);
    }
    if (w == -1 && errno != ECHILD) {
        perror("wait");
        exit(EXIT_FAILURE);
    }
    return EXIT_SUCCESS;
}
