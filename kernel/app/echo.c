#include "bareio.h"
#include "barelib.h"

#define MAX_STRING_SIZE 1024

extern int readLineInto(char *);

byte strEquals(char *str1, char *str2) {
  while (true) {
    if (*str1 != *str2) {
      return 0;
    }
    if (*str1 == NULL) {
      return 1;
    }
    ++str1;
    ++str2;
  }
  return 1;
}

/*
 * 'builtin_echo' reads in a line of text from the UART
 * and prints it.  It will continue to do this until the
 * line read from the UART is empty (indicated with a \n
 * followed immediately by another \n).
 */
byte builtin_echo(char *arg) {
  arg += 5;
  if (*arg == NULL) {
    int charsRead = 0;
    while (true) {
      char args[MAX_STRING_SIZE] = {};
      charsRead += readLineInto(args);
      if (strEquals(args, "")) {
        return charsRead;
      }
      kprintf("%s\n", args);
    }
  } else {
    kprintf("%s\n", arg);
  }
  return 0;
}
