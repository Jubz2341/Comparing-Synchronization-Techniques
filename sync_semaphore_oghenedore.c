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
for (int i = 0; i < NUM_INCREMENTS; i++) {
sem_wait(&sem);
counter ++;
sem_post(&sem);
}
return NULL;
}

int main() {
	pthread_t threads[NUM_THREADS];
	clock_t start, end;
	counter = 0;
	start = clock();
	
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
end = clock();

sem_destroy(&sem);

printf ("Semaphore Version:\n");
printf ("Final counter: %d\n", counter);
printf ("Execution time: %.6f seconds\n\n", ((double) (end - start)) / CLOCKS_PER_SEC);

return 0;
}
