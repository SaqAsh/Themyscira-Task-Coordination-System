#define _XOPEN_SOURCE 500

#include "dontmodify.h"
#include <openssl/sha.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_ELVES 5

/* Global Variables -- Add more if you need! */
int total_tasks;
pthread_mutex_t mutex;
sem_t empty_list;
sem_t full_list;

/* Function Prototypes for pthreads */
void *diana(void *);
void *amazon_worker(void *);

/* Don't change the function prototypes below;
   they are your API for how the house elves do work */

/* Removes a task from the list of things to do
   To be run by: Amazon worker threads
   Takes no arguments
   NOT thread safe!
   return: a pointer to a task for a worker to do
*/
task *take_task();

/* Perform the provided task
   To be run by: Amazon worker threads
   argument: pointer to task to be done
   IS thread safe
   return: nothing
*/
void do_work(task *todo);

/* Put tasks in the list for workers to do
   To be run by: Diana
   argument: how many tasks to put in the list
   NOT thread safe
   return: nothing
*/
void post_tasks(int howmany);

/* Used to unlock a mutex, if necessary, if a thread
   is cancelled when blocked on a semaphore
*/
void amazon_worker_cleanup(void *);

/* Complete the implementation of main() */

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s total_tasks\n", argv[0]);
    return -1;
  }
  /* Init global variables here */
  total_tasks = atoi(argv[1]);
  pthread_mutex_init(&mutex, NULL);
  sem_init(&empty_list, 0, 1);
  sem_init(&full_list, 0, 0);

  printf("There are %d tasks to do today.\n", total_tasks);

  /* Launch threads here */
  pthread_t diana_worker;
  pthread_create(&diana_worker, NULL, diana, NULL);

  /* Wait for Diana to be done */
  pthread_join(diana_worker, NULL);
  /* Cleanup Global Variables here */
  pthread_mutex_destroy(&mutex);
  sem_destroy(&empty_list);
  sem_destroy(&full_list);
  return 0;
}

/* Write the implementation of diana() */

void *diana(void *arg) {
  // note that the argument "arg" is not being used here
  while (1) {
  }
}

/* Complete the implementation of amazon_worker() */

void *amazon_worker(void *ignore) {
  /* The following function call registers the cleanup
     handler to make sure that pthread_mutex_t locks
     are unlocked if the thread is cancelled. It must
     be bracketed with a call to pthread_cleanup_pop
     so don't change this line or the other one */
  pthread_cleanup_push(amazon_worker_cleanup, NULL);
  while (1) {
  }
  /* This cleans up the registration of the cleanup handler */
  pthread_cleanup_pop(0);
}

/* Implement unlocking of any pthread_mutex_t mutex types
   that are locked in the amazon_worker thread, if any
*/
void amazon_worker_cleanup(void *arg) {}
