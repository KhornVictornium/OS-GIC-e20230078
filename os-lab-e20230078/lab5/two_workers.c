#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

struct job {
    int id;
    int steps;
    int result;
};

static void *worker(void *arg) {
    struct job *j = arg;
    struct timespec ts = { .tv_sec = 0, .tv_nsec = 20 * 1000 * 1000L };
    for (int i = 0; i < j->steps; i++) {
        nanosleep(&ts, NULL);
        j->result += j->id;
    }
    printf("worker %d finished\n", j->id);
    return NULL;
}

int main(void) {
    struct job a = {4, 3, 0}, b = {7, 5, 0};

    pthread_t thread_a, thread_b;
    int rc;

    rc = pthread_create(&thread_a, NULL, worker, &a);
    if (rc) {
        fprintf(stderr, "create a: %s\n", strerror(rc));
        return 1;
    }

    rc = pthread_create(&thread_b, NULL, worker, &b);
    if (rc) {
        fprintf(stderr, "create b: %s\n", strerror(rc));
        return 1;
    }

    rc = pthread_join(thread_a, NULL);
    if (rc) {
        fprintf(stderr, "join a: %s\n", strerror(rc));
        return 1;
    }

    rc = pthread_join(thread_b, NULL);
    if (rc) {
        fprintf(stderr, "join b: %s\n", strerror(rc));
        return 1;
    }

    printf("A result=%d B result=%d\n", a.result, b.result);
    printf("main finishing\n");

    return 0;
}
