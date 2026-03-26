#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>

static volatile sig_atomic_t done = 0;
static volatile sig_atomic_t qcount = 0;
static int qsig = 0;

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

static void handler(int sig) {
    if (sig == qsig) {
        qcount++;
        if (qcount >= 3) done = 1;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) return EXIT_FAILURE;
    int t = atoi(argv[1]);
    if (t <= 0) return EXIT_FAILURE;
    qsig = parse_sig(argv[2]);
    if (qsig <= 0) return EXIT_FAILURE;
    if (signal(qsig, handler) == SIG_ERR) { perror("signal"); return EXIT_FAILURE; }
    while (!done) pause();
    return EXIT_SUCCESS;
}
