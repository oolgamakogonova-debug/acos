
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>

static int parse_sig(const char *name) {
    FILE *fp = popen("kill -l", "r");
    if (!fp) { perror("popen"); exit(EXIT_FAILURE); }
    char buf[4096];
    size_t n = fread(buf, 1, sizeof(buf) - 1, fp);
    if (ferror(fp)) { perror("fread"); pclose(fp); exit(EXIT_FAILURE); }
    buf[n] = '\0';
    if (pclose(fp) == -1) { perror("pclose"); exit(EXIT_FAILURE); }
    int num = 1;
    for (char *tok = strtok(buf, " \t\n"); tok; tok = strtok(NULL, " \t\n")) {
        if (!isdigit((unsigned char)tok[0])) {
            if (strcmp(tok, name) == 0) return num;
            num++;
        }
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) return EXIT_FAILURE;
    pid_t pid = (pid_t)atoi(argv[1]);
    int sig = parse_sig(argv[2]);
    if (sig <= 0) return EXIT_FAILURE;
    if (kill(pid, sig) == -1) { perror("kill"); return EXIT_FAILURE; }
    return EXIT_SUCCESS;
}
