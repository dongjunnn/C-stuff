#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_LEN 1000000

int array[ARRAY_LEN], actual_max = -1;

#define NUM_THREADS 10

void populate_array() {
    int i;

    srand(time(NULL));
    for (i = 0; i < ARRAY_LEN; i++) {
        array[i] = rand() % 100000;
        if (array[i] > actual_max) {
            actual_max = array[i];
        }
    }
}

void *findmax(void *myindex) {
    int ndx = (int) myindex;
    int elts_per_thread = ARRAY_LEN / NUM_THREADS;
    int start = ndx * elts_per_thread;
    int end = start + elts_per_thread;
    int max = -1, i;
    for (i = start; i < end; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    printf("Largest value found by thread %d is %d\n", ndx, max);
    pthread_exit((void *) max);
}

int main() {
    int i;
    pthread_t tid[NUM_THREADS];

    populate_array();
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&tid[i], NULL, findmax, (void *) i);
    }   

    int curr_max = -1;
    void *ret = 0;

    for (i=0; i<NUM_THREADS; i++) {
        pthread_join(tid[i], &ret);
        if ((int) ret > curr_max) {
            curr_max = (int) ret;
        }   
    }
    
    printf("All threads done. Maximum is %d. Actual maximum is %d\n", curr_max, actual_max);
    if (curr_max == actual_max) {
        printf("Correct result!\n");
    } else {
        printf("Incorrect result!\n");
    }
    
    return 0;
}