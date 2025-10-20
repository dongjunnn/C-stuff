#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void* t1(void *p) {
  int ndx = (int) p;
  usleep((ndx % 5) * 1000);
  printf("I am thread %d\n", ndx);
  pthread_exit(NULL);
}

#define NUM_THREADS 10

int main() {
  int i;
  pthread_t tid[NUM_THREADS];

  for (int i=0; i<NUM_THREADS; i++) {
    pthread_create(&tid[i], NULL, t1, (void *) i);
  }
  for (int i=0; i<NUM_THREADS; i++) {
    pthread_join(tid[i], NULL);
  }
  printf("All threads completed\n");

  return 0;
}