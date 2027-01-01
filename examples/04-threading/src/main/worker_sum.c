#include "worker_sum.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { worker_count = 4, additions_per_worker = 1000 };

struct shared_sum {
    pthread_mutex_t mutex;
    unsigned total;
};

struct worker {
    struct shared_sum *shared;
    unsigned increment;
};

static void *add_to_sum(void *data) {
    const struct worker *worker = data;
    struct shared_sum *shared = worker->shared;
    for (unsigned i = 0; i < additions_per_worker; ++i) {
        if (pthread_mutex_lock(&shared->mutex) != 0) return data;
        shared->total += worker->increment;
        if (pthread_mutex_unlock(&shared->mutex) != 0) return data;
    }
    return NULL;
}

bool sum_on_workers(unsigned *total) {
    struct shared_sum shared = {0};
    if (pthread_mutex_init(&shared.mutex, NULL) != 0) {
        fputs("threading: mutex initialization failed\n", stderr);
        return false;
    }

    struct worker workers[worker_count];
    pthread_t threads[worker_count];
    unsigned started = 0;
    for (; started < worker_count; ++started) {
        workers[started] = (struct worker){&shared, started + 1};
        const int error = pthread_create(&threads[started], NULL, add_to_sum, &workers[started]);
        if (error != 0) {
            fprintf(stderr, "threading: pthread_create: %s\n", strerror(error));
            break;
        }
    }

    bool ok = started == worker_count;
    for (unsigned i = 0; i < started; ++i) {
        void *worker_error;
        const int error = pthread_join(threads[i], &worker_error);
        if (error != 0) {
            fprintf(stderr, "threading: pthread_join: %s\n", strerror(error));
            // The worker may still be using the stack-owned shared state.
            abort();
        }
        if (worker_error) {
            fputs("threading: worker mutex operation failed\n", stderr);
            ok = false;
        }
    }
    if (pthread_mutex_destroy(&shared.mutex) != 0) {
        fputs("threading: mutex cleanup failed\n", stderr);
        return false;
    }
    *total = shared.total;
    return ok;
}
