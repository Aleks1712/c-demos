#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * mutex_counter.c
 *
 * Same idea as race_counter.c, but fixed with a mutex:
 * only one thread at a time can increment and print the shared counter.
 */

#define NTHREADS 10

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static int counter = 0;

static void *worker(void *arg) {
  int id = *(int *)arg;

  pthread_mutex_lock(&lock);
  counter++;
  unsigned long tid = (unsigned long)pthread_self();
  printf("message=%d tid=%lu counter=%d\n", id, tid, counter);
  pthread_mutex_unlock(&lock);

  return NULL;
}

int main(void) {
  pthread_t threads[NTHREADS];
  int values[NTHREADS];

  for (int i = 0; i < NTHREADS; i++) {
    values[i] = i;
    if (pthread_create(&threads[i], NULL, worker, &values[i]) != 0) {
      fprintf(stderr, "pthread_create failed\n");
      return 1;
    }
  }

  for (int i = 0; i < NTHREADS; i++) {
    (void)pthread_join(threads[i], NULL);
  }

  printf("final counter=%d (expected %d)\n", counter, NTHREADS);
  return 0;
}

