#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * condvar_barrier.c
 *
 * Demo: A simple "barrier" using a condition variable.
 *
 * Requirement:
 * - Even-numbered threads increment the shared counter first.
 * - Odd-numbered threads wait until ALL even threads have finished.
 *
 * This avoids the timing hack (sleep) seen in many beginner examples.
 */

#define NTHREADS 10

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t evens_done_cv = PTHREAD_COND_INITIALIZER;

static int counter = 0;
static int evens_finished = 0;

static void *worker(void *arg) {
  int id = *(int *)arg;
  unsigned long tid = (unsigned long)pthread_self();

  pthread_mutex_lock(&lock);

  if ((id % 2) == 0) {
    evens_finished++;
    if (evens_finished == (NTHREADS / 2)) {
      /* Last even thread releases all waiting odd threads. */
      pthread_cond_broadcast(&evens_done_cv);
    }
  } else {
    while (evens_finished < (NTHREADS / 2)) {
      pthread_cond_wait(&evens_done_cv, &lock);
    }
  }

  counter++;
  printf("id=%d tid=%lu counter=%d (evens_finished=%d)\n", id, tid, counter,
         evens_finished);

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

