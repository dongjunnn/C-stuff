#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int sum = 0;
void *addone(void *p) {
    for(int i=0; i<10000; i++) {
        sum++;
        usleep(i%1000);
    }
    pthread_exit(NULL);
}

int main() {

    int i;

    pthread_t tid[10];
    for(i=0; i<10; i++)
        pthread_create(&tid[i], NULL, addone, NULL);

    for(i=0; i<10; i++)
        pthread_join(tid[i], NULL);

    printf("Final value of sum = %d\n", sum);

    return 0;
}
