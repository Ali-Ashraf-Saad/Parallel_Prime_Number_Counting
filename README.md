# Parallel Prime Number Counting in C (MPI and Pthreads)

A parallel programming project that counts the prime numbers in the inclusive range `[2, N]` using two parallel programming approaches in C:

- **MPI (Message Passing Interface):** distributes the work among multiple processes.
- **Pthreads (POSIX Threads):** distributes the work among multiple threads in one process and uses a mutex to protect shared data.

Both implementations use the same primality-testing algorithm and cyclic work distribution.

## Project Objectives

- Implement `is_prime(long long n)` to determine whether a number is prime.
- Handle special cases, including numbers less than `2`.
- Optimize primality testing by checking odd divisors only up to the square root of the number.
- Divide the range `[2, N]` among processes or threads without duplicate or missing assignments.
- Calculate a local prime count for each process or thread.
- Combine local results to produce the final count.
- Prevent race conditions in the Pthreads implementation using a mutex.
- Validate the results with different values of `N` and different numbers of processes or threads.

## Repository Contents

| File | Description |
|---|---|
| `parallel_MPI.c` | MPI implementation of parallel prime counting. |
| `parallel_Pthreads.c` | Pthreads implementation using a mutex. |
| `explain_parallel_MPI.pdf` | Explanation of the MPI implementation. |
| `explain_Pthreads_Prime_Counting.docx` | Editable explanation of the Pthreads implementation. |
| `explain_Pthreads_Prime_Counting.pdf` | PDF explanation of the Pthreads implementation. |
| `MPI_Project_Team.pdf` | MPI project team information. |
| `Pthreads_Project_Team.pdf` | Pthreads project team information. |
| `README.md` | English project documentation. |
| `README_AR.md` | Arabic project documentation. |

## Algorithm Overview

### 1. Primality Testing: `is_prime`

A prime number is an integer greater than `1` whose only positive divisors are `1` and itself.

The `is_prime` function follows these steps:

1. Return `0` if `n < 2`.
2. Return `1` if `n == 2`.
3. Return `0` if `n` is even and greater than `2`.
4. Test odd divisors starting at `3`, increasing by `2` each iteration.
5. Stop when `i > sqrt(n)`. The implementation uses `i <= n / i` instead of `i * i <= n` to avoid potential integer overflow.
6. If no divisor is found, return `1`.

The function returns `1` for prime numbers and `0` otherwise.

### 2. Cyclic Work Distribution

Both implementations use cyclic distribution. If the number of processes or threads is `P`, and the current process or thread ID is `id`, the first assigned number is:

```c
2 + id
```

The next assigned number is obtained by adding `P`:

```c
for (long long i = 2 + id; i <= N; i += P)
```

For example, with four processes or threads:

| ID | Numbers tested |
|---|---|
| 0 | 2, 6, 10, 14, 18, ... |
| 1 | 3, 7, 11, 15, 19, ... |
| 2 | 4, 8, 12, 16, 20, ... |
| 3 | 5, 9, 13, 17, ... |

This assignment covers every number in `[2, N]` exactly once.

## MPI Implementation

The MPI program uses multiple **processes**. Each process has its own local variables and calculates a `local_count`.

Important MPI functions:

- `MPI_Init`: initializes the MPI environment.
- `MPI_Comm_rank`: gets the current process rank.
- `MPI_Comm_size`: gets the total number of processes.
- `MPI_Bcast`: broadcasts `N` from process `0` to all processes.
- `MPI_Reduce`: combines local counts using `MPI_SUM` and stores the result on process `0`.
- `MPI_Finalize`: shuts down the MPI environment.

### Compile and Run

Compile:

```bash
mpicc parallel_MPI.c -o parallel_mpi
```

Run with `N = 100` and `P = 4` processes:

```bash
mpirun -np 4 ./parallel_mpi 100
```

General usage:

```bash
mpirun -np P ./parallel_mpi N
```

- `N`: upper limit of the range.
- `P`: number of MPI processes.

## Pthreads Implementation

The Pthreads program uses multiple **threads** inside one process. Each thread receives its own ID and checks its assigned numbers. It counts the prime numbers it finds in a private variable named `local_count`.

After completing its work, each thread adds its local result to the shared variable `total_count`.

### Race Condition and Mutex

The variable `total_count` is shared by all threads. If multiple threads update it at the same time, a **race condition** may occur and some increments may be lost.

To prevent this, the program uses a **mutex**:

```c
pthread_mutex_lock(&mutex);

total_count += local_count;

pthread_mutex_unlock(&mutex);
```

The critical section is:

```c
total_count += local_count;
```

The mutex ensures that only one thread at a time can execute this shared update.

Each thread first counts locally and enters the critical section only once. This reduces mutex locking and keeps the implementation simple.

Other important Pthreads functions:

- `pthread_create`: creates a new thread.
- `pthread_join`: waits for a thread to finish.
- `pthread_mutex_init`: initializes the mutex.
- `pthread_mutex_lock`: locks the mutex.
- `pthread_mutex_unlock`: unlocks the mutex.
- `pthread_mutex_destroy`: destroys the mutex after the threads finish.

### Compile and Run

Compile:

```bash
gcc -Wall -Wextra -pthread parallel_Pthreads.c -o parallel_pthreads
```

Run with `N = 100` and `P = 4` threads:

```bash
./parallel_pthreads 100 4
```

General usage:

```bash
./parallel_pthreads N P
```

- `N`: upper limit of the range.
- `P`: number of Pthreads.

## Example Output

For either implementation, using an upper limit of `100` and four processes or threads, the expected prime count is `25`.

Pthreads example:

```text
Range: [2, 100]
Number of prime numbers: 25
Threads: 4
```

The MPI version reports the number of processes instead of threads.

## MPI vs. Pthreads

| Aspect | MPI | Pthreads |
|---|---|---|
| Parallel unit | Process | Thread |
| Memory model | Separate process memory spaces | Threads share process memory |
| Work distribution | Cyclic distribution using `rank` and `size` | Cyclic distribution using thread ID and thread count |
| Result collection | `MPI_Reduce` | Shared `total_count` protected by a mutex |
| Synchronization | MPI communication operations | `pthread_mutex_t` |

## Summary

The project demonstrates two ways to solve the same parallel computing problem in C. The MPI version distributes the work among processes and combines their results using `MPI_Reduce`. The Pthreads version distributes the work among threads and uses a mutex to protect the shared result from race conditions.

Both implementations count prime numbers in `[2, N]` and use cyclic distribution to assign each candidate number to exactly one parallel worker.
