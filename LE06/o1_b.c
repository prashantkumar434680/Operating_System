#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define TERMS 100
#define NUM_THREADS 4

typedef struct {
    double x;
    int start;
    int end;
    double partial_sum;
} thread_arg;

void *compute_partial_sum(void *args) {
    thread_arg *arg = (thread_arg *)args;
    arg->partial_sum = 0;
    
    for (int n = arg->start; n <= arg->end; n++) {
        double term = 1;
        for (int i = 1; i <= n; i++) {
            term *= arg->x / i;
        }
        arg->partial_sum += term;
    }
    
    return NULL;
}

int main() {
    double x, total_sum = 0;
    printf("Enter the value of x: ");
    scanf("%lf", &x);
    
    pthread_t threads[NUM_THREADS];
    thread_arg args[NUM_THREADS];
    int terms_per_thread = TERMS / NUM_THREADS;
    
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].x = x;
        args[i].start = i * terms_per_thread;
        if(i == NUM_THREADS - 1)
        args[i].end = TERMS - 1;
        else
        args[i].end = (i + 1) * terms_per_thread - 1;
        pthread_create(&threads[i], NULL, compute_partial_sum, &args[i]);
    }
    
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += args[i].partial_sum;
    }
    
    printf("e^%.2lf =  %.2lf\n", x, total_sum);
    printf("Actual value = %.2lf\n", exp(x));
    
    return 0;
}