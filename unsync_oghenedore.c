#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <stdatomic.h>
#include <sched.h>

#define NUM_THREADS 5
#define NUM_INCREMENTS 1000

atomic_int counter = 0;

void* increment_unsync(void* arg) {
(void)arg;
for (int i = 0; i < NUM_INCREMENTS; i++) {
// Individually atomic operations, but the read-modify-write is not atomic.
int value = atomic_load_explicit(&counter, memory_order_relaxed);
sched_yield();
atomic_store_explicit(&counter, value + 1, memory_order_relaxed);
}
return NULL;
}

int main() {
	pthread_t threads[NUM_THREADS];
	struct timespec start, end;
        counter = 0;
	clock_gettime(CLOCK_MONOTONIC, &start);
	for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, increment_unsync, NULL) != 0) {
		perror("pthread_create");
	exit(EXIT_FAILURE);
}

}

	for (int i = 0; i < NUM_THREADS; i++) {
	pthread_join(threads[i], NULL);
}

	clock_gettime(CLOCK_MONOTONIC, &end);
printf("Unsynchronized Version:\n");
printf("Final counter: %d\n", atomic_load(&counter));
printf("Execution time: %.6f seconds\n\n", (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9);
return 0;
}
