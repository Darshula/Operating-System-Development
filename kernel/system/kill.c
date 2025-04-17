#include "barelib.h"
#include "interrupts.h"
#include "semaphore.h"
#include "syscall.h"
#include "thread.h"

/*  Takes an index into the thread_table. If that thread is not free (in use),
 *  sets the thread to defunct and raises a RESCHED syscall.
 */
int32 kill_thread(uint32 threadid) {
  if (threadid >= NTHREADS || thread_table[threadid].state == TH_FREE) {
    return -1; // Return if the requested thread is invalid or already free
  }

  for (int i = 0; i < NTHREADS; ++i) {
    // Identify all children of the thread
    if (thread_table[i].parent == threadid) {
      thread_table[i].state = TH_FREE; // Reap running children threads
    }
  }
  //  Set the thread's state to TH_DEFUNCT
  thread_table[threadid].state = TH_DEFUNCT;
  post_sem(&thread_table[threadid].semaphore);
  raise_syscall(RESCHED); // schedules another thread
  return 0;
}
