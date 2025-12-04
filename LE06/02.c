#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>

#define MAX_SIZE 1000

typedef struct {
    int thread_id;
    int num_threads;
    int M, N;
    int (*matrix1)[MAX_SIZE];
    int (*matrix2)[MAX_SIZE];
    int (*result)[MAX_SIZE];
} ThreadData;

void* multiply(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int rows_per_thread = data->M / data->num_threads;
    int extra_rows = data->M % data->num_threads;
    
    int start_row = data->thread_id * rows_per_thread;
    if (data->thread_id < extra_rows) {
        start_row += data->thread_id;
    } else {
        start_row += extra_rows;
    }
    
    int end_row = start_row + rows_per_thread;
    if (data->thread_id < extra_rows) {
        end_row++;
    }
    
    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < data->N; j++) {
            data->result[i][j] = 0;
            for (int k = 0; k < data->N; k++) {
                data->result[i][j] += data->matrix1[i][k] * data->matrix2[k][j];
            }
        }
    }
    
    return NULL;
}

void generate_random_matrix(int M, int N, int matrix[][MAX_SIZE], const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file");
        exit(1);
    }
    
    fprintf(file, "%d %d\n", M, N);
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 100;
            fprintf(file, "%d ", matrix[i][j]);
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

void read_matrix(int* M, int* N, int matrix[][MAX_SIZE], const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(1);
    }
    
    fscanf(file, "%d %d", M, N);
    for (int i = 0; i < *M; i++) {
        for (int j = 0; j < *N; j++) {
            fscanf(file, "%d", &matrix[i][j]);
        }
    }
    fclose(file);
}

void write_result(int M, int N, int result[][MAX_SIZE]) {
    FILE* file = fopen("multiplication.out", "w");
    if (!file) {
        perror("Failed to open output file");
        exit(1);
    }
    
    fprintf(file, "%d %d\n", M, N);
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            fprintf(file, "%d ", result[i][j]);
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

double get_current_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}

void performance_test() {
    int sizes[][2] = {{100, 100}, {500, 500}, {1000, 1000}};
    int thread_counts[] = {1, 2, 4, 8};
    int experiment_no = 1;
    
    printf("| Experiment No. | Size of the matrices | Number of Threads | Execution Time |\n");
    printf("|----------------|----------------------|-------------------|----------------|\n");
    
    for (int s = 0; s < sizeof(sizes)/sizeof(sizes[0]); s++) {
        int M = sizes[s][0];
        int N = sizes[s][1];
        
        int matrix1[MAX_SIZE][MAX_SIZE];
        int matrix2[MAX_SIZE][MAX_SIZE];
        int result[MAX_SIZE][MAX_SIZE];
        
        // Generate matrices
        generate_random_matrix(M, N, matrix1, "matrix1.txt");
        generate_random_matrix(N, M, matrix2, "matrix2.txt");
        
        for (int t = 0; t < sizeof(thread_counts)/sizeof(thread_counts[0]); t++) {
            int num_threads = thread_counts[t];
            
            pthread_t threads[num_threads];
            ThreadData thread_data[num_threads];
            
            double start_time = get_current_time();
            
            // Create threads
            for (int i = 0; i < num_threads; i++) {
                thread_data[i].thread_id = i;
                thread_data[i].num_threads = num_threads;
                thread_data[i].M = M;
                thread_data[i].N = N;
                thread_data[i].matrix1 = matrix1;
                thread_data[i].matrix2 = matrix2;
                thread_data[i].result = result;
                
                pthread_create(&threads[i], NULL, multiply, &thread_data[i]);
            }
            
            // Wait for threads to complete
            for (int i = 0; i < num_threads; i++) {
                pthread_join(threads[i], NULL);
            }
            
            double end_time = get_current_time();
            double execution_time = end_time - start_time;
            
            printf("| %-14d | %-20dx%d | %-17d | %-14f |\n", 
                   experiment_no++, M, N, num_threads, execution_time);
        }
    }
}

int main() {
    int M, N;
    int matrix1[MAX_SIZE][MAX_SIZE];
    int matrix2[MAX_SIZE][MAX_SIZE];
    int result[MAX_SIZE][MAX_SIZE];
    
    // Generate random matrices (or read from files)
    printf("Enter matrix dimensions M and N: ");
    scanf("%d %d", &M, &N);
    
    srand(time(NULL));
    generate_random_matrix(M, N, matrix1, "matrix1.txt");
    generate_random_matrix(N, M, matrix2, "matrix2.txt");
    
    // Alternatively, read from existing files
    // read_matrix(&M, &N, matrix1, "matrix1.txt");
    // read_matrix(&N, &M, matrix2, "matrix2.txt");
    
    int num_threads;
    printf("Enter number of threads: ");
    scanf("%d", &num_threads);
    
    pthread_t threads[num_threads];
    ThreadData thread_data[num_threads];
    
    double start_time = get_current_time();
    
    // Create threads
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num_threads = num_threads;
        thread_data[i].M = M;
        thread_data[i].N = N;
        thread_data[i].matrix1 = matrix1;
        thread_data[i].matrix2 = matrix2;
        thread_data[i].result = result;
        
        pthread_create(&threads[i], NULL, multiply, &thread_data[i]);
    }
    
    // Wait for threads to complete
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    
    double end_time = get_current_time();
    double execution_time = end_time - start_time;
    
    // Write result to file
    write_result(M, N, result);
    
    // Print performance data
    printf("\nPerformance Data:\n");
    printf("| Experiment No. | Size of the matrices | Number of Threads | Execution Time |\n");
    printf("|----------------|----------------------|-------------------|----------------|\n");
    printf("| 1              | %dx%d                | %d                | %f sec     |\n", 
           M, N, num_threads, execution_time);
    
    return 0;
}