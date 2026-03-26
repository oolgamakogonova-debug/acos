#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <queue_name> <message>\n", argv[0]);
        return EXIT_FAILURE;
    }
    const char *qname = argv[1];
    const char *msg   = argv[2];
    mqd_t mqd = mq_open(qname, O_WRONLY | O_CREAT, 0644, NULL);
    if (mqd == (mqd_t)-1) {
        perror("mq_open");
        return EXIT_FAILURE;
    }
    if (mq_send(mqd, msg, strlen(msg) + 1, 1) == -1) {
        perror("mq_send");
        mq_close(mqd);
        return EXIT_FAILURE;
    }
    if (mq_close(mqd) == -1) {
        perror("mq_close");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
