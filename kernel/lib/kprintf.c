#include <bareio.h>
#include <barelib.h>

/*
 *  In this file, we will write a 'kprintf' function used for the rest of
 *  the semester.  In is recommended  you  try to make your  function as
 *  flexible as possible to allow you to implement  new features  in the
 *  future.
 *  Use "va_arg(ap, int)" to get the next argument in a variable length
 *  argument list.
 */

static int64 pow(int base, int power) {
  if (base == 0) {
    return 0;
  }
  if (power == 0) {
    return 1;
  }
  int64 val = 1;
  for (int i = 0; i < power; ++i) {
    val *= base;
  }
  return val;
}

static void printNumber(int64 number, int base) {
  int basePower = 1;
  while (number / pow(base, basePower)) {
    ++basePower;
  }

  char numAsStr[basePower + 1];
  numAsStr[basePower] = '\0';

  for (int position = 0; position < basePower; ++position) {
    int64 nextNumber = (number / pow(base, basePower - position - 1) % base);
    if (nextNumber > 9) {
      nextNumber -= 10;
      nextNumber += '1';
    }
    numAsStr[position] = '0' + nextNumber;
  }
  kprintf(numAsStr);
}

void kprintf(const char *format, ...) {
  va_list argsList = nullptr;
  va_start(argsList, format);

  while (*format) {
    if (*format == '%') {
      ++format;
      if (*format == 's') {
        ++format;
        char *substitutedString = va_arg(argsList, char *);
        kprintf(substitutedString);
      } else if (*format == 'd') {
        ++format;

        uint32 arg = va_arg(argsList, uint32);

        printNumber(arg, 10);
      } else if (*format == 'x') {
        ++format;

        uint32 arg = va_arg(argsList, uint32);

        kprintf("0x");

        printNumber(arg, 16);
      }
    } else {
      uart_putc(*format++);
    }
  }

  va_end(argsList);
}
