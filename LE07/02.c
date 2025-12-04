#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<unistd.h>

#define Buffer_Size 5

int buffer[Buffer_Size];
int count = 0;
int in = 0;
int out = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_producer = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_consumer = PTHREAD_COND_INITIALIZER;

void *producer(void *arg){
    int item;
    for(int i=0;i<10;i++){
        item = rand() % 100;

        pthread_mutex_lock(&mutex);
        //wait if Buffer is Full
        while(count == Buffer_Size){
            pthread_cond_wait(&cond_producer,&mutex);
        }

        //Add item to buffer
        buffer[in] = item;
        in = (in + 1) % Buffer_Size;
        
        //send a signal to consumer
        pthread_cond_signal(&cond_consumer);
        pthread_mutex_unlock(&mutex);

        //Simulate time Buffer
        sleep(1);
    }

    return NULL;
}

void *consumer(void *args){
    int item;
    for(int i=0;i<10;i++){
        pthread_mutex_lock(&mutex);
        
        //wait if buffer is empty
        while(count == 0){
            pthread_cond_wait(&cond_consumer,&mutex);
        }

        //Remove item from buffer
        item = buffer[out];
        out = (out + 1) % Buffer_Size;
        count--;

        printf("Consumed : %d\n",item);

        // signal send to producer that the buffer produce
        pthread_cond_signal(&cond_producer);
        pthread_mutex_unlock(&mutex);

        sleep(2);
    }
    return NULL;
}

int main(){
    pthread_t producer_thread, consumer_thread;

    pthread_mutex_init(&mutex,NULL);

    pthread_create(&producer_thread,NULL,producer,NULL);
    pthread_create(&consumer_thread,NULL,consumer,NULL);

    pthread_join(producer_thread,NULL);
    pthread_join(consumer_thread,NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond_consumer);
    pthread_cond_destroy(&cond_producer);

    return 0;
}