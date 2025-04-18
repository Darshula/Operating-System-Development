#include "bareio.h"
#include "barelib.h"
#include "interrupts.h"
#include "queue.h"
#include "tty.h"
#include "thread.h"

void display_kernel_info(void) {
  /* Pre-boot student code goes here */
  /* ------------------------------- */

  kprintf("Kernel start: %x\n", &text_start);
  kprintf("--Kernel size: %d\n", &data_start - &text_start);
  kprintf("Globals start: %x\n", &data_start);
  kprintf("Heap/Stack start: %x\n", &mem_start);
  kprintf("--Free Memory Available: %d\n", &mem_end - &mem_start);

  /* ------------------------------- */
}

/*
 *  This function calls any initialization functions to set up
 *  devices and other systems.
 */
void initialize(void) {
  init_uart();
  init_interrupts();
  init_queues();
  init_tty();
  init_threads();
}
