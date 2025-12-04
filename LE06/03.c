#include<stdio.h>
#include<pthread.h>
#include<stdlib.h>
#include<unistd.h>

#define NUM_THREAD 4
#define EARLY_THREADS 2

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
int early_threads_completed = 0;

void *early_executed_thread(void *args) {
    int id = *(int *)args;
    
    printf("Early thread %d started work\n", id);
    sleep(1);
    printf("Early thread %d completed work\n", id);

    pthread_mutex_lock(&mutex);
    early_threads_completed++;

    if(early_threads_completed == EARLY_THREADS) {
        pthread_cond_broadcast(&cond);
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void *late_thread(void *args) {
    int id = *(int *)args;
    
    pthread_mutex_lock(&mutex);
    while(early_threads_completed < EARLY_THREADS) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    printf("Late thread %d started work\n", id);
    sleep(1);
    printf("Late thread %d completed work\n", id);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREAD];
    int thread_ids[NUM_THREAD];

    // Create early threads
    for(int i = 0; i < EARLY_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, early_executed_thread, &thread_ids[i]);
    }

    // Create late threads
    for(int i = EARLY_THREADS; i < NUM_THREAD; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, late_thread, &thread_ids[i]);
    }

    // Wait for all threads
    for(int i = 0; i < NUM_THREAD; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Program completed successfully\n");
    return 0;
}