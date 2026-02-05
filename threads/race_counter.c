#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * race_counter.c
 *
 * Intentionally demonstrates a data race:
 * multiple threads increment a shared counter WITHOUT synchronization.
 *
 * Expected outcome: the final counter value may be < NTHREADS due to lost updates.
 */

#define NTHREADS 10

static int counter = 0;

static void *worker(void *arg) {
  int id = *(int *)arg;

  /* Data race: counter++ is not atomic. */
  counter++;

  unsigned long tid = (unsigned long)pthread_self();
  printf("message=%d tid=%lu counter=%d\n", id, tid, counter);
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

