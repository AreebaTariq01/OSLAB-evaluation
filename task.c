#include <stdio.h>
#include <pthread.h>

#define SIZE 20
#define THREADS 4

// Structure to pass data to each thread
struct ThreadData {
    int start;
    int end;
};

// The array to sum
int arr[SIZE];

// Function executed by each thread
void* calculate_sum(void* arg) {
    struct ThreadData* data = (struct ThreadData*)arg;
    int sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += arr[i];
    }
    printf("Thread handling elements %d to %d → Partial Sum = %d\n", data->start, data->end, sum);

    // Return sum as a pointer
    int* result = (int*)malloc(sizeof(int));
    *result = sum;
    return result;
}

int main() {
    pthread_t tid[THREADS];
    struct ThreadData threadData[THREADS];
    int totalSum = 0;

    // Initialize array with 1 to 20
    for (int i = 0; i < SIZE; i++) {
        arr[i] = i + 1;
    }

    // Create 4 threads, each handling 5 elements
    for (int i = 0; i < THREADS; i++) {
        threadData[i].start = i * 5;
        threadData[i].end = threadData[i].start + 4;
        pthread_create(&tid[i], NULL, calculate_sum, &threadData[i]);
    }

    // Collect results from all threads
    for (int i = 0; i < THREADS; i++) {
        int* partialSum;
        pthread_join(tid[i], (void**)&partialSum);
        totalSum += *partialSum;
        free(partialSum);
    }

    printf("\nTotal Sum = %d\n", totalSum);
    return 0;
}
