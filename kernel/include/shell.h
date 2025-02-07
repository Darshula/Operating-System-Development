#ifndef H_SHELL
#define H_SHELL

#include "barelib.h"

#define MAX_STRING_SIZE 1024

byte shell(char *);
byte builtin_echo(char *);
byte builtin_hello(char *);

void readLineInto(char **);
byte strEquals(char *, char *);

#endif
