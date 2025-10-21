
#include <stdio.h>
#include <pthread.h>

pthread_mutex_t mutex;

int sum = 0;


void *addone(void *p) {
    for(int i=0; i<10000; i++){
        pthread_mutex_lock(&mutex);
        sum++;
        pthread_mutex_unlock(&mutex);
    }

    pthread_exit(NULL);
}

int main() {

    int i;

    pthread_t tid[10];

    pthread_mutex_init(&mutex, NULL);
    for(i=0; i<10; i++)
        pthread_create(&tid[i], NULL, addone, NULL);

    for(i=0; i<10; i++)
        pthread_join(tid[i], NULL);

    printf("Final value of sum = %d\n", sum);

    pthread_mutex_destroy(&mutex);

    return 0;
}

