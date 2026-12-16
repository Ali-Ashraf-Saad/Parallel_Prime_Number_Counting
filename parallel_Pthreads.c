/*
 * parallel_Pthreads.c
 * Pthreads parallel prime-counting program.
 *
 * Usage:
 *   gcc parallel_Pthreads.c -o parallel_Pthreads -pthread
 *   ./parallel_Pthreads N P
 * EX:
 *   ./parallel_Pthreads 100 4
 *
 * N -> upper limit of the range
 * P -> number of threads
 * Counts prime numbers in the inclusive range [2, N].
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

long long total_count = 0;

pthread_mutex_t mutex;

typedef struct {
    long long N;
    int id;
    int num_threads;
} ThreadData;

// Check if a number is prime
int is_prime(long long n)
{
    if (n < 2)
        return 0;

    if (n == 2)
        return 1;

    if (n % 2 == 0)
        return 0;

    for (long long i = 3; i <= n / i; i += 2)
        if (n % i == 0)
            return 0;

    return 1;
}

// Thread function
void* count_primes(void* arg)
{
    ThreadData* data = (ThreadData*)arg;

    long long local_count = 0;

    // Each thread checks its assigned numbers
    for (long long i = 2 + data->id;
         i <= data->N;
         i += data->num_threads)
    {
        if (is_prime(i))
            local_count++;
    }

    // Critical Section
    pthread_mutex_lock(&mutex);

    total_count += local_count;

    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s N P\n", argv[0]);
        return 1;
    }

    long long N = atoll(argv[1]);
    int P = atoi(argv[2]);

    if (N < 0 || P <= 0)
    {
        printf("Invalid input\n");
        return 1;
    }

    pthread_t threads[P];
    ThreadData data[P];

    pthread_mutex_init(&mutex, NULL);

    // Create threads
    for (int i = 0; i < P; i++)
    {
        data[i].N = N;
        data[i].id = i;
        data[i].num_threads = P;

        pthread_create(&threads[i], NULL,
                       count_primes, &data[i]);
    }

    // Wait for all threads
    for (int i = 0; i < P; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("Range: [2, %lld]\n", N);
    printf("Number of prime numbers: %lld\n", total_count);
    printf("Threads: %d\n", P);

    pthread_mutex_destroy(&mutex);

    return 0;
}