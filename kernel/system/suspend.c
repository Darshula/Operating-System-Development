#include "barelib.h"
#include "interrupts.h"
#include "queue.h"
#include "syscall.h"
#include "thread.h"

/* Takes a index into the thread table of a thread to suspend. If the thread is
 * not in the running or ready state, returns an error. Otherwise, sets the
 * thread's state to suspended and raises a RESCHED syscall to schedule a
 * different thread. Returns the threadid to confirm suspension. */

int32 suspend_thread(uint32 threadid) {
  if (thread_table[threadid].state != TH_RUNNING &&
      thread_table[threadid].state != TH_READY) {
    return -1;
  }

  if (thread_table[threadid].state == TH_READY) {
    queue_t *readyThread = &queue_table[threadid];
    if (readyThread->qprev != NULL) {
      readyThread->qprev->qnext = readyThread->qnext;
    }
    if (readyThread->qnext != NULL) {
      readyThread->qnext->qprev = readyThread->qprev;
    }
    if (ready_list.qnext == readyThread) {
      ready_list.qnext = readyThread->qnext;
    }
    readyThread->qnext = NULL;
    readyThread->qprev = NULL;
    readyThread->key = 0;
  }

  thread_table[threadid].state = TH_SUSPEND;
  (void)raise_syscall(RESCHED);
  return (int32)threadid;
}
