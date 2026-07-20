#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_ACCOUNTS 2
#define INITIAL_BALANCE 1000.0

typedef struct {
    int account_id;
    double balance;
    pthread_mutex_t lock;
} Account;

Account accounts[NUM_ACCOUNTS];
int threads_finished[2] = {0, 0};

void transfer(int from_id, int to_id, double amount, int thread_num) {
    printf("Thread %d: Attempting transfer from %d to %d\n", thread_num, from_id, to_id);

    pthread_mutex_lock(&accounts[from_id].lock);
    printf("Thread %d: Locked account %d\n", thread_num, from_id);

    usleep(100);

printf("Thread %d: Waiting for account %d\n", thread_num, to_id);
    pthread_mutex_lock(&accounts[to_id].lock);

    accounts[from_id].balance -= amount;
    accounts[to_id].balance += amount;

    pthread_mutex_unlock(&accounts[to_id].lock);
    pthread_mutex_unlock(&accounts[from_id].lock);

    threads_finished[thread_num - 1] = 1;
}

void* thread1_func(void* arg) {
    transfer(0, 1, 50.0, 1);
    return NULL;
}

void* thread2_func(void* arg) {
    transfer(1, 0, 100.0, 2);
    return NULL;
}

int main() {
    pthread_t t1, t2;

    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].account_id = i;
        accounts[i].balance = INITIAL_BALANCE;
        if (pthread_mutex_init(&accounts[i].lock, NULL) != 0) {
            perror("Failed to initialize mutex");
            return 1;
        }
    }
printf("Initial balances: Account 0 = %.2f, Account 1 = %.2f\n", accounts[0].balance, accounts[1].balance);
    printf("--------------------------------------------------\n");

    pthread_create(&t1, NULL, thread1_func, NULL);
    pthread_create(&t2, NULL, thread2_func, NULL);

    int seconds_elapsed = 0;
    while (seconds_elapsed < 3) {
        sleep(1);
        seconds_elapsed++;
        if (threads_finished[0] && threads_finished[1]) {
            break;
        }
    }

    printf("--------------------------------------------------\n");
if (!threads_finished[0] && !threads_finished[1]) {
        printf("DEADLOCK DETECTED! Threads are permanently stuck (no progress for %d seconds).\n", seconds_elapsed);
        printf("Thread 1 is holding Account 0 and waiting for Account 1\n");
        printf("Thread 2 is holding Account 1 and waiting for Account 0\n");
    } else {
        printf("Final balances: Account 0 = %.2f, Account 1 = %.2f\n", accounts[0].balance, accounts[1].balance);
    }

    pthread_mutex_destroy(&accounts[0].lock);
    pthread_mutex_destroy(&accounts[1].lock);

    return 0;
}

