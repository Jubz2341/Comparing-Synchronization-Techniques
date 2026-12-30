#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_INCREMENTS 1000

int counter = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void* increment_condition(void* arg) {
(void)arg;
for (int i = 0; i < NUM_INCREMENTS; i++) {
pthread_mutex_lock(&mutex);
counter++;
if (counter == NUM_THREADS * NUM_INCREMENTS) pthread_cond_signal(&cond);
pthread_mutex_unlock(&mutex);
}
return NULL;
}

int main() {
	pthread_t threads[NUM_THREADS];
	struct timespec start, end;
	counter = 0;
	clock_gettime(CLOCK_MONOTONIC, &start);
	
	for(int i = 0; i < NUM_THREADS; i++) {
	if (pthread_create(&threads[i], NULL, increment_condition, NULL) !=0) {
	perror("pthread_create");
	exit (EXIT_FAILURE);
}
}
	
    // Wait for the shared completion predicate, not merely a signal.
    pthread_mutex_lock(&mutex);
    while (counter < NUM_THREADS * NUM_INCREMENTS)
        pthread_cond_wait(&cond, &mutex);
    pthread_mutex_unlock(&mutex);

	for(int i = 0; i < NUM_THREADS; i++) {
	pthread_join(threads[i], NULL);
}
clock_gettime(CLOCK_MONOTONIC, &end);

printf ("Condition Variable:\n");
printf ("Final counter: %d\n", counter);
printf ("Execution time: %.6f seconds\n\n", (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9);

pthread_mutex_destroy(&mutex);
pthread_cond_destroy(&cond);

return 0;
}
