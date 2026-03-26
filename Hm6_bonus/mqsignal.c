#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>
#include <string.h>
#include <signal.h>
#include <errno.h>
#include <unistd.h>

static mqd_t  mqd    = (mqd_t)-1;
static char  *qname  = NULL;

void handler(int sig) {
    (void)sig;
    if (mqd != (mqd_t)-1) {
        mq_close(mqd);
        mq_unlink(qname);
    }
    _exit(EXIT_SUCCESS);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <queue_name>\n", argv[0]);
        return EXIT_FAILURE;
    }
    qname = argv[1];
    struct mq_attr attr = {0, 10, 1024, 0};
    mqd = mq_open(qname, O_RDONLY | O_CREAT, 0644, &attr);
    if (mqd == (mqd_t)-1) {
        perror("mq_open");
        return EXIT_FAILURE;
    }
    struct sigaction sa = { .sa_handler = handler };
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        mq_close(mqd);
        mq_unlink(qname);
        return EXIT_FAILURE;
    }
    char *buf = malloc(attr.mq_msgsize);
    if (!buf) {
        perror("malloc");
        mq_close(mqd);
        mq_unlink(qname);
        return EXIT_FAILURE;
    }
    while (1) {
        ssize_t bytes = mq_receive(mqd, buf, attr.mq_msgsize, NULL);
        if (bytes == -1) {
            if (errno == EINTR) break;
            perror("mq_receive");
            break;
        }
        buf[bytes] = '\0';
        if (strcmp(buf, "QUIT") == 0) {
            break;
        }
        printf("%s\n", buf);
    }
    free(buf);
    if (mq_close(mqd) == -1) {
        perror("mq_close");
        return EXIT_FAILURE;
    }
    if (mq_unlink(qname) == -1) {
        perror("mq_unlink");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
