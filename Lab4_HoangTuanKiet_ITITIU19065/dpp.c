#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_PHIL 100

sem_t forks[MAX_PHIL]; 
sem_t plates;           
int N;                  // number of philosophers

void *philosopher(void *num) {
    int id = *(int *)num;
    int left = id;
    int right = (id + 1) % N;

    while (1) {
        printf("Philosopher %d is thinking", id);
        sleep(rand() % 3 + 1);

        printf("Philosopher %d is starving", id);

        // lấy đĩa ăn (chỉ có 2 đĩa)
        sem_wait(&plates);

        // để tránh deadlock: chẵn lấy trái trước, lẻ lấy phải trước
        if (id % 2 == 0) {
            sem_wait(&forks[left]);
            sem_wait(&forks[right]);
        } else {
            sem_wait(&forks[right]);
            sem_wait(&forks[left]);
        }

        printf("Philosopher %d is eating ", id);
        sleep(rand() % 2 + 1);

        // trả nĩa
        sem_post(&forks[left]);
        sem_post(&forks[right]);

        // trả đĩa
        sem_post(&plates);

        printf("Philosopher %d finished eating and starts thinking again\n  ", id);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    printf("Enter number of philosophers: ");
    scanf("%d", &N);

    if (N <= 3 || N > MAX_PHIL) {
        printf("Number of philosophers must >3\n");
        return 1;
    }

    pthread_t tid[MAX_PHIL];
    int id[MAX_PHIL];

    // initialize fork and plate
    for (int i = 0; i < N; i++)
        sem_init(&forks[i], 0, 1);
    sem_init(&plates, 0, 2); 

    // create pthread
    for (int i = 0; i < N; i++) {
        id[i] = i;
        pthread_create(&tid[i], NULL, philosopher, &id[i]);
    }

    // wait for thread
    for (int i = 0; i < N; i++)
        pthread_join(tid[i], NULL);

    // destroy semaphore
    for (int i = 0; i < N; i++)
        sem_destroy(&forks[i]);
    sem_destroy(&plates);

    return 0;
}
