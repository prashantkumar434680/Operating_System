#include<stdio.h>
#include<pthread.h>
#define num_threads 5


void *thread_function(void *id){
    int thread_id = *(int *)id;
    int result;
    result = pthread_mutex_trylock(&mutex);

    if(result == 0){
        printf("Thread %d: Acquired mutex lock using trylock\n",thread_id);
    }
    else{
        printf("Thread %d: Waiting for mutex lock...\n", thread_id);
        pthread_mutex_lock(&mutex);
        printf("Thread %d: Acquired mutex lock\n", thread_id);
    }

    // Critical section
    printf("Thread %d: Counter before increment: %d\n", thread_id, count);
    count++;
    printf("Thread %d: Counter after increment: %d\n", thread_id, count);
    
    // Simulate some work
    sleep(1);
    
    // Release the mutex
    pthread_mutex_unlock(&mutex);
    printf("Thread %d: Released mutex lock\n", thread_id);
    
    pthread_exit(NULL);
}

int count = 0;
pthread_mutex_t mutex;
pthread_mutexattr_t muttex_attr;

int main(){
pthread_t thraeds[num_threads];
int thraeds_id[num_threads];

pthread_mutexattr_init(&muttex_attr);
pthread_mutexattr_settype(&muttex_attr,PTHREAD_MUTEX_NORMAL);

pthraed_mutex_init(&mutex,&muttex_attr);

for(int i=0;i<num_threads;i++){
    thraeds_id[i] = i+1;
    pthread_create(&thraeds[i],NULL,thread_function,&thraeds_id[i]);
}


for(int i=0;i<num_threads;i++){
    pthread_join(thraeds[i],NULL);
}

// Destroy the mutex_lock;
pthread_mutex_destroy(&mutex);
pthread_mutexattr_destroy(&muttex_attr);
}