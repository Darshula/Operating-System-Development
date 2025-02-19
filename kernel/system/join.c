#include "bareio.h"
#include "barelib.h"
#include "interrupts.h"
#include "syscall.h"
#include "thread.h"

/*  Takes an index into the thread_table. If the thread is TH_DEFUNCT, mark the
 * thread as TH_FREE and return its `retval`. Otherwise raise RESCHED and loop
 * to check again later.
 */

int32 join_thread(uint32 threadid) {
  if (thread_table[threadid].state == TH_FREE) {
    return -1;
  }
  while (thread_table[threadid].state != TH_DEFUNCT) {
    (void)raise_syscall(RESCHED);
  }
  byte return_value = thread_table[threadid].retval;
  thread_table[threadid].state = TH_FREE;
  return return_value;
}
