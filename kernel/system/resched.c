#include "bareio.h"
#include "barelib.h"
#include "queue.h"
#include "thread.h"

/* 'resched' places the current running thread into the ready state and places
 * it onto the tail of the ready queue. Then it gets the head of the ready queue
 * and sets this  new thread as the 'current_thread'. Finally, 'resched' uses
 * 'ctxsw' to swap from the old thread to the new thread.
 */
void resched(void) {
  int32 next_thread = dequeue_thread(&ready_list);

  if (next_thread == -1) {
    return;
  }

  if (thread_table[current_thread].state == TH_RUNNING) {
    thread_table[current_thread].state = TH_READY;
    enqueue_thread(&ready_list, current_thread);
  }

  thread_table[next_thread].state = TH_RUNNING;

  uint32 old_thread = current_thread;
  current_thread = (uint32)next_thread;

  ctxsw(&(thread_table[current_thread].stackptr),
        &(thread_table[old_thread].stackptr));
}
