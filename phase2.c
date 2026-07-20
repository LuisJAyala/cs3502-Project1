#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 3
#define INITIAL_BALANCE 1000.0

double global_balance = INITIAL_BALANCE;
pthread_mutex_t balance_lock;

void* teller_thread(void* arg) {
    int teller_id = *(int*)arg;
    unsigned int seed = time(NULL) + pthread_self(); 

    int op = rand_r(&seed) % 2;
    double amount = 10.0 + (rand_r(&seed) % 19 * 10); 

    pthread_mutex_lock(&balance_lock);

double current_balance = global_balance;

    printf("Thread %d: %s %.2f\n", 
           teller_id, 
           (op == 0) ? "Depositing" : "Withdrawing", 
           amount);

    usleep(100);

    if (op == 0) {
        current_balance += amount;
    } else {
        current_balance -= amount;
    }
    
    global_balance = current_balance;

    pthread_mutex_unlock(&balance_lock);

    return NULL;
}
int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    if (pthread_mutex_init(&balance_lock, NULL) != 0) {
        perror("Failed to initialize mutex");
        return 1;
    }

    printf("Initial balance: %.2f\n", global_balance);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, teller_thread, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }
for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final balance: %.2f\n", global_balance);

    pthread_mutex_destroy(&balance_lock);

    return 0;
}
