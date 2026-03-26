#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int *a;
long long total;
pthread_mutex_t m;

struct P { int s, e; };

void *worker(void *p) {
    struct P *r = p;
    long long sum = 0;
    for (int i = r->s; i < r->e; i++) sum += a[i];
    pthread_mutex_lock(&m);
    total += sum;
    pthread_mutex_unlock(&m);
    return NULL;
}

int main() {
    int N;
    if (scanf("%d", &N) != 1 || N < 4) return 1;
    a = malloc(N * sizeof *a);
    srand(time(NULL));
    for (int i = 0; i < N; i++) a[i] = rand() % 100;

    pthread_mutex_init(&m, NULL);

    const int T = 4;
    pthread_t th[T];
    struct P part[T];
    int base = N / T, rem = N % T, off = 0;

    for (int i = 0; i < T; i++) {
        part[i].s = off;
        part[i].e = off + base + (i < rem);
        off = part[i].e;
        pthread_create(&th[i], NULL, worker, &part[i]);
    }

    for (int i = 0; i < N; i++) printf("%d ", a[i]);
    putchar('\n');

    for (int i = 0; i < T; i++) pthread_join(th[i], NULL);

    printf("%lld\n", total);

    free(a);
    pthread_mutex_destroy(&m);
    return 0;
}
