#include "semaphore.h"
#include "bareio.h"
#include "barelib.h"
#include "interrupts.h"
#include "queue.h"
#include "syscall.h"

uint32 dequeue_semaphore(queue_t *sem_queue);
void enqueue_semaphore(queue_t *sem_queue, uint32 threadid);

/*
 * All Semaphore operations should use a mutex to prevent another thread
 * from modifying the semaphore and corrupt the struct due to a poorly
 * timed clock tick.
 */

byte global_mutex = 0;

/*
 * Creates a semaphore_t structure and initializes it to base values. The count
 * is assigned to the semaphore's key value
 */
semaphore_t create_sem(int32 count) {
  semaphore_t semaphore = {S_USED, {count, NULL, NULL}};
  return semaphore;
}

/*
 * Marks a semaphore as free and release all waiting threads
 */
int32 free_sem(semaphore_t *sem) {
  if (sem->state == S_FREE) {
    return -1;
  }

  lock_mutex(&global_mutex);

  while (sem->queue.qnext != NULL) {
    int32 waitingThreadId = dequeue_semaphore(&sem->queue);
    thread_table[waitingThreadId].state = TH_READY;
    enqueue_thread(&ready_list, waitingThreadId);
  }
  sem->queue.key = 0;
  sem->state = S_FREE;
  release_mutex(&global_mutex);

  (void)raise_syscall(RESCHED);

  return 0;
}

/*
 * Decrements the given semaphore if it is in use. If the semaphore is less
 * than 0, marks the thread as waiting and switches to another another thread.
 */
int32 wait_sem(semaphore_t *sem) {
  if (sem->state == S_FREE) {
    return -1;
  }

  lock_mutex(&global_mutex);

  --sem->queue.key;

  if (sem->queue.key < 0) {
    int32 currentThreadId = dequeue_thread(&sem->queue);
    enqueue_thread(&sem->queue, currentThreadId);
    thread_table[currentThreadId].state = TH_WAITING;
    (void)raise_syscall(RESCHED);
  }

  release_mutex(&global_mutex);

  return 0;
}

/*
 * Increments the given semaphore if it is in use. Resume the next waiting
 * thread (if any).
 */
int32 post_sem(semaphore_t *sem) {
  if (sem->state == S_FREE) {
    return -1;
  }

  lock_mutex(&global_mutex);

  ++sem->queue.key;

  if (sem->queue.key <= 0) {
    uint32 waitingThreadId = dequeue_thread(&sem->queue);
    if (waitingThreadId != -1) {
      thread_table[waitingThreadId].state = TH_READY;
      enqueue_thread(&ready_list, waitingThreadId);
    }
  }

  release_mutex(&global_mutex);

  (void)raise_syscall(RESCHED);

  return 0;
}

uint32 dequeue_semaphore(queue_t* semaphore_queue) {
  if (semaphore_queue->qnext == NULL) {
      return -1;  // Empty queue
  }
  queue_t* first_entry = semaphore_queue->qnext;
  semaphore_queue->qnext = first_entry->qnext;
  if (semaphore_queue->qnext == NULL) {
      semaphore_queue->qprev = NULL; 
  } else {
      semaphore_queue->qnext->qprev = NULL;
  }
  uint32 thread_id = first_entry - queue_table;
  first_entry->qnext = NULL;
  first_entry->qprev = NULL;
  return thread_id;
}
