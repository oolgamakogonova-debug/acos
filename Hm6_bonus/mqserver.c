#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <queue_name>\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char *qname = argv[1];
    mq_unlink(qname);
    struct mq_attr attr = {0, 10, 1024, 0};
    mqd_t mqd = mq_open(qname, O_RDONLY | O_CREAT, 0644, &attr);
    if (mqd == (mqd_t)-1) {
        perror("mq_open");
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
            perror("mq_receive");
            break;
        }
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
