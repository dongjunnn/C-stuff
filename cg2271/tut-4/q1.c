#include <stdio.h>
#include <pthread.h>

void* t1(void *p) {
  int ndx = (int) p;
  printf("I am thread %d\n", ndx);
  pthread_exist(NULL);
}

