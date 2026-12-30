#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <semaphore.h>

#define NUM_THREADS 5
#define NUM_INCREMENTS 1000

int counter = 0;
sem_t sem;

void* increment_semaphore(void* arg) {
(void)arg;
for (int i = 0; i < NUM_INCREMENTS; i++) {
sem_wait(&sem);
counter ++;
sem_post(&sem);
}
return NULL;
}

int main() {
	pthread_t threads[NUM_THREADS];
	struct timespec start, end;
	counter = 0;
	clock_gettime(CLOCK_MONOTONIC, &start);
	
	if (sem_init(&sem, 0, 1) != 0) {
	perror("sem_init");
	exit(EXIT_FAILURE);
}
	for (int i = 0; i < NUM_THREADS; i++) {
	if (pthread_create(&threads[i], NULL, increment_semaphore, NULL) !=0) {
	perror("pthread_create");
        exit(EXIT_FAILURE);
}
}
	for (int i =0; i < NUM_THREADS; i++) {
	pthread_join(threads[i], NULL);
}
clock_gettime(CLOCK_MONOTONIC, &end);

sem_destroy(&sem);

printf ("Semaphore Version:\n");
printf ("Final counter: %d\n", counter);
printf ("Execution time: %.6f seconds\n\n", (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9);

return 0;
}
