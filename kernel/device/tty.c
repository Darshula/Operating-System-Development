#include "tty.h"
#include "barelib.h"
#include "interrupts.h"
#include "semaphore.h"

ring_buffer_t tty_in;
ring_buffer_t tty_out;

void ring_putc(char character, ring_buffer_t *buffer) {
  uint32 tail = (buffer->head + buffer->count) % TTY_BUFFLEN;
  buffer->buffer[tail] = character;
  ++buffer->count;
}

char ring_getc(ring_buffer_t *buffer) {
  uint32 currentHead = buffer->head;
  char character = buffer->buffer[currentHead];
  currentHead = (currentHead + 1) % TTY_BUFFLEN;
  buffer->head = currentHead;
  --buffer->count;
  return character;
}

/*  Initialize the `tty_in_sem` and `tty_out_sem` semaphores  *
 *  for later TTY calls.                                      */
void init_tty(void) {
  tty_in.sem = create_sem(0);
  tty_out.sem = create_sem(TTY_BUFFLEN);
}

/*  Get a character  from the `tty_in`  buffer and remove  *
 *  it from the circular buffer.  If the buffer is empty,  *
 *  wait on  the semaphore  for data to be  placed in the  *
 *  buffer by the UART.                                    */
char tty_getc(void) {
  wait_sem(&tty_in.sem);

  char character = ring_getc(&tty_in);

  return character;
}

/*  Place a character into the `tty_out` buffer and enable  *
 *  uart interrupts.   If the buffer is  full, wait on the  *
 *  semaphore  until notified  that there  space has  been  *
 *  made in the  buffer by the UART. */
void tty_putc(char character) {
  wait_sem(&tty_out.sem);

  ring_putc(character, &tty_out);
  set_uart_interrupt(1);
}
