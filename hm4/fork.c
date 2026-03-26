#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid1 = fork();
    if (pid1 < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid1 == 0) {
        printf("Hello from Child 1 (PID %d, PPID %d)\n", getpid(), getppid());
        pid_t pid2 = fork();
        if (pid2 < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }
        if (pid2 == 0) {
            printf("Hello from Child 2 (PID %d, PPID %d)\n", getpid(), getppid());
            exit(EXIT_SUCCESS);
        } else {
            int status2;
            if (waitpid(pid2, &status2, 0) < 0) {
                perror("waitpid");
                exit(EXIT_FAILURE);
            }
            printf("Child 2 exited with status %d\n", WEXITSTATUS(status2));
            exit(EXIT_SUCCESS);
        }
    } else {
        printf("Hello from Parent (PID %d)\n", getpid());
        int status1;
        if (waitpid(pid1, &status1, 0) < 0) {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }
        printf("Child 1 exited with status %d\n", WEXITSTATUS(status1));
    }
    return EXIT_SUCCESS;
}
