#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s command output_file\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    const char *cmd = argv[1];
    const char *outfile = argv[2];
    int fd = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }
    if (dup2(fd, STDOUT_FILENO) < 0) {
        perror("dup2");
        close(fd);
        exit(EXIT_FAILURE);
    }
    close(fd);
    execlp(cmd, cmd, (char *)NULL);
    perror("execlp");
    exit(EXIT_FAILURE);
}
