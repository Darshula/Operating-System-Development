#include "sleep.h"
#include "barelib.h"
#include "queue.h"
#include "syscall.h"
#include "thread.h"

/*  Places the thread into a sleep state and inserts it into the
 *  sleep list.
 */
int32 sleedp_thread(uint32 threadid, uint32 delay) {
  dequeue_thread(&ready_list);
  uint32 relativeDelay = 0;
  queue_t *newSleepEntry = &queue_table[threadid];
  if (newSleepEntry->qprev != NULL || newSleepEntry->qnext != NULL) {
    newSleepEntry->qprev->qnext = newSleepEntry->qnext;
    newSleepEntry->qnext->qprev = newSleepEntry->qprev;
    newSleepEntry->qprev = NULL;
    newSleepEntry->qnext = NULL;
  }

  queue_t *sleepEntry = sleep_list.qnext;
  if (sleepEntry == &sleep_list) {
    newSleepEntry->key = delay - sleepEntry->key;
    newSleepEntry->qprev = &sleep_list;
    newSleepEntry->qnext = &sleep_list;
    sleep_list.qnext = newSleepEntry;
    sleep_list.qprev = newSleepEntry;
  } else {
    for (; relativeDelay + sleepEntry->key < delay;
         sleepEntry = sleepEntry->qnext) {
      relativeDelay += sleepEntry->key;
    }
    relativeDelay = delay - relativeDelay;
    newSleepEntry->qprev = sleepEntry->qprev;
    newSleepEntry->qnext = sleepEntry;
    sleepEntry->qprev->qnext = newSleepEntry;
    sleepEntry->qprev = newSleepEntry;
    while (sleepEntry != &sleep_list) {
      sleepEntry->key += newSleepEntry->key;
      sleepEntry = sleepEntry->qnext;
    }
  }
  thread_table[threadid].state = TH_SLEEP;
  (void)raise_syscall(RESCHED);
  return 0;
}

int32 sleep_thread(uint32 threadid, uint32 delay) {
  if (threadid >= NTHREADS || thread_table[threadid].state == TH_FREE) {
      return -1;
  }

  if (thread_table[threadid].state == TH_READY) {
      queue_t* newSleepEntry = &queue_table[threadid];
      if (newSleepEntry->qprev != NULL || newSleepEntry->qnext != NULL) {
          newSleepEntry->qprev->qnext = newSleepEntry->qnext;
          newSleepEntry->qnext->qprev = newSleepEntry->qprev;
          newSleepEntry->qprev = NULL;
          newSleepEntry->qnext = NULL;
      }
  }

  queue_t* sleepEntry = &queue_table[threadid];
  sleepEntry->key = delay;

  if (sleep_list.qnext == &sleep_list) {
      sleepEntry->qprev = &sleep_list;
      sleepEntry->qnext = &sleep_list;
      sleep_list.qnext = sleepEntry;
      sleep_list.qprev = sleepEntry;
  } else {
      queue_t* threadToUpdate = sleep_list.qnext;
      uint32 relativeDelay = 0;

      while (threadToUpdate != &sleep_list && relativeDelay + threadToUpdate->key <= delay) {
          relativeDelay += threadToUpdate->key;
          threadToUpdate = threadToUpdate->qnext;
      }

      sleepEntry->key = delay - relativeDelay;
      sleepEntry->qprev = threadToUpdate->qprev;
      sleepEntry->qnext = threadToUpdate;
      threadToUpdate->qprev->qnext = sleepEntry;
      threadToUpdate->qprev = sleepEntry;

      if (threadToUpdate != &sleep_list) {
          threadToUpdate->key -= sleepEntry->key;
      }
  }
  
  thread_table[threadid].state = TH_SLEEP;

  (void)raise_syscall(RESCHED);

  return 0;
}

/*  If the thread is in the sleep state, remove the thread from the
 *  sleep queue and resumes it.
 */

 int32 unsleep_thread(uint32 tid) {
  if (tid >= NTHREADS || thread_table[tid].state != TH_SLEEP) {
      return -1;
  }

  queue_t* node = &queue_table[tid];
  if (node->qprev == NULL || node->qnext == NULL) {
      return -1;  
  }

  node->qprev->qnext = node->qnext;
  node->qnext->qprev = node->qprev;

  if (node->qnext != &sleep_list) {
      node->qnext->key += node->key;
  }

  node->qprev = NULL;
  node->qnext = NULL;

  thread_table[tid].state = TH_READY;
  enqueue_thread(&ready_list, tid);

  (void)raise_syscall(RESCHED);

  return 0;
}
