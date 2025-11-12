#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <queue>
#include <unistd.h>
using namespace std;

#define MAX_BUFFER 3
#define TOTAL_ITEMS 5 // number of items to produce/consume

queue<int> buffer;
sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t mutex_lock;

void* producer(void* arg)
{
    int id = *((int*)arg);
    for (int item = 1; item <= TOTAL_ITEMS; item++)
    {
        sem_wait(&empty_slots);              // wait if buffer full
        pthread_mutex_lock(&mutex_lock);     // lock critical section
        
        buffer.push(item);
        cout << "Producer " << id << " produced item " << item << endl;
        
        pthread_mutex_unlock(&mutex_lock);
        sem_post(&full_slots);               // signal that item is available
        sleep(1);
    }
    pthread_exit(NULL);
}

void* consumer(void* arg)
{
    int id = *((int*)arg);
    for (int i = 1; i <= TOTAL_ITEMS; i++)
    {
        sem_wait(&full_slots);               // wait if buffer empty
        pthread_mutex_lock(&mutex_lock);     // lock critical section
        
        int item = buffer.front();
        buffer.pop();
        cout << "Consumer " << id << " consumed item " << item << endl;
        
        pthread_mutex_unlock(&mutex_lock);
        sem_post(&empty_slots);              // signal that a slot is empty
        sleep(3);
    }
    pthread_exit(NULL);
}

int main()
{
    pthread_t prodThread, consThread;
    int pid = 1, cid = 1;

    // initialize mutex and semaphores
    pthread_mutex_init(&mutex_lock, NULL);
    sem_init(&empty_slots, 0, MAX_BUFFER);
    sem_init(&full_slots, 0, 0);

    // create threads
    pthread_create(&prodThread, NULL, producer, &pid);
    pthread_create(&consThread, NULL, consumer, &cid);

    // wait for threads to finish
    pthread_join(prodThread, NULL);
    pthread_join(consThread, NULL);

    // cleanup
    pthread_mutex_destroy(&mutex_lock);
    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);

    cout << "\nAll items produced and consumed successfully ✅" << endl;
    return 0;
}