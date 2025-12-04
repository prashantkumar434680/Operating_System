#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    double a, b, c;
    int has_real_roots;
    double root1_real, root1_imag;
    double root2_real, root2_imag;
} thread_arg;

void *calculate_root(void *args) {
    thread_arg *arg = (thread_arg *)args;
    double discriminant = arg->b * arg->b - 4 * arg->a * arg->c;

    if (discriminant >= 0) {
        arg->has_real_roots = 1;
        arg->root1_real = (-arg->b + sqrt(discriminant)) / (2 * arg->a);
        arg->root2_real = (-arg->b - sqrt(discriminant)) / (2 * arg->a);
        arg->root1_imag = arg->root2_imag = 0.0;
    } else {
        arg->has_real_roots = 0;
        double real_part = -arg->b / (2 * arg->a);
        double imag_part = sqrt(-discriminant) / (2 * arg->a);
        arg->root1_real = arg->root2_real = real_part;
        arg->root1_imag = imag_part;
        arg->root2_imag = -imag_part;
    }
    return NULL;
}

int main() {
    double a, b, c;
    printf("Enter the coefficients a, b, c: ");
    scanf("%lf %lf %lf", &a, &b, &c);

    pthread_t threads[NUM_THREADS];
    thread_arg args[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].a = a;
        args[i].b = b;
        args[i].c = c;
        pthread_create(&threads[i], NULL, calculate_root, &args[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    if (args[0].has_real_roots) {
        printf("Real roots:\n");
        printf("Root 1 = %.2lf\n", args[0].root1_real);
        printf("Root 2 = %.2lf\n", args[0].root2_real);
    } else {
        printf("Complex roots:\n");
        printf("Root 1 = %.2lf + %.2lfi\n", args[0].root1_real, args[0].root1_imag);
        printf("Root 2 = %.2lf - %.2lfi\n", args[0].root2_real, -args[0].root2_imag);
    }

    return 0;
}