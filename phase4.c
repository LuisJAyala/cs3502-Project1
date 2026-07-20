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

void transfer(int from_id, int to_id, int thread_num) {
    unsigned int seed = time(NULL) + pthread_self();
    double amount = 10.0 + (rand_r(&seed) % 19 * 10);

printf("Thread %d: Attempting transfer from %d to %d\n", thread_num, from_id, to_id);

    int first_lock = (from_id < to_id) ? from_id : to_id;
    int second_lock = (from_id < to_id) ? to_id : from_id;

    pthread_mutex_lock(&accounts[first_lock].lock);
    printf("Thread %d: Locked account %d\n", thread_num, first_lock);

    usleep(100);

    printf("Thread %d: Waiting for account %d\n", thread_num, second_lock);
    pthread_mutex_lock(&accounts[second_lock].lock);
    printf("Thread %d: Locked account %d\n", thread_num, second_lock);

    printf("Thread %d: Withdrawing %.2f from Account %d\n", thread_num, amount, from_id);
    accounts[from_id].balance -= amount;

    printf("Thread %d: Adding %.2f to Account %d\n", thread_num, amount, to_id);
    accounts[to_id].balance += amount;
pthread_mutex_unlock(&accounts[second_lock].lock);
    pthread_mutex_unlock(&accounts[first_lock].lock);

    threads_finished[thread_num - 1] = 1;
}

void* thread1_func(void* arg) {
    transfer(0, 1, 1);
    return NULL;
}

void* thread2_func(void* arg) {
    transfer(1, 0, 2);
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
        printf("DEADLOCK DETECTED! Threads are permanently stuck.\n");
    } else {
        printf("SUCCESS: No deadlock occurred! Transactions completed smoothly.\n");
        printf("Final balances: Account 0 = %.2f, Account 1 = %.2f\n", accounts[0].balance, accounts[1].balance);
    }

    pthread_mutex_destroy(&accounts[0].lock);
    pthread_mutex_destroy(&accounts[1].lock);

    return 0;
}

