#include "bareio.h"
#include "barelib.h"
#include "interrupts.h"
#include "queue.h"
#include "syscall.h"
#include "thread.h"

/* Takes a index into the thread table of a thread to resume. If the thread is
 * already ready or running, returns an error. Otherwise, adds the thread to
 * the ready list, sets the thread's state to ready and raises a RESCHED syscall
 * to schedule a new thread. Returns the threadid to confirm resumption.
 */

int32 resume_thread(uint32 threadid) {
  if (threadid >= NTHREADS) {
    return -1;
  }
  if (thread_table[threadid].state != TH_SUSPEND) {
    return -1;
  }
  thread_table[threadid].state = TH_READY;
  int32 readylistResult = enqueue_thread(&ready_list, threadid);
  if (readylistResult == -1) {
    thread_table[threadid].state = TH_SUSPEND;
    return -1;
  }
  (void)raise_syscall(RESCHED);
  return (int32)threadid;
}
