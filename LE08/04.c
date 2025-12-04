#include <stdio.h>
#include <pthread.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
pid_t parent_printed = fork();

void* child_thread(void* arg) {
    pthread_mutex_lock(&mutex);
    while (!parent_printed) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);
    
    printf("Second\n");
    return NULL;
}

int main() {
    pthread_t child;
  
    pthread_create(&child, NULL, child_thread, NULL);

    printf("First\n");
    
    pthread_mutex_lock(&mutex);
    parent_printed = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
    
    pthread_join(child, NULL);
    
    return 0;
}