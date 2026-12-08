#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_INCREMENTS 1000

int counter = 0;
pthread_mutex_t mutex;
pthread_cond_t cond;

void* increment_condition(void* arg) {
for (int i = 0; i < NUM_INCREMENTS; i++) {
pthread_mutex_lock(&mutex);
counter++;
pthread_cond_signal(&cond);
pthread_mutex_unlock(&mutex);
}
return NULL;
}

int main() {
	pthread_t threads[NUM_THREADS];
	clock_t start, end;
	counter = 0;
	start = clock();
	
	for(int i = 0; i < NUM_THREADS; i++) {
	if (pthread_create(&threads[i], NULL, increment_condition, NULL) !=0) {
	perror("pthread_create");
	exit (EXIT_FAILURE);
}
}
	
	for(int i = 0; i < NUM_THREADS; i++) {
	pthread_join(threads[i], NULL);
}
end = clock();

printf ("Condition Variable:\n");
printf ("Final counter: %d\n", counter);
printf ("Execution time: %.6f seconds\n\n", ((double) (end - start)) / CLOCKS_PER_SEC);

pthread_mutex_destroy(&mutex);
pthread_cond_destroy(&cond);

return 0;
}
