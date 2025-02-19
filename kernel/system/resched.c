#include "bareio.h"
#include "barelib.h"
#include "thread.h"

/* 'resched' places the current running thread into the ready state and places
 * it onto the tail of the ready queue. Then it gets the head of the ready queue
 * and sets this  new thread as the 'current_thread'. Finally, 'resched' uses
 * 'ctxsw' to swap from the old thread to the new thread.
 */
void resched(void) {
  uint32 next_thread = 0;
  for (; next_thread < NTHREADS; ++next_thread) {
    if (thread_table[(next_thread + current_thread) % NTHREADS].state ==
        TH_READY) {
      break;
    }
  }
  next_thread = (next_thread + current_thread) % NTHREADS;
  if (thread_table[current_thread].state == TH_RUNNING) {
    thread_table[current_thread].state = TH_READY;
  }
  thread_table[next_thread].state = TH_RUNNING;

  uint32 old_thread = current_thread;
  current_thread = next_thread;

  ctxsw(&(thread_table[current_thread].stackptr),
        &(thread_table[old_thread].stackptr));
}
