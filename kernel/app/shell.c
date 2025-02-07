#include "shell.h"
#include "bareio.h"
#include "barelib.h"

#define PROMPT "bareOS$ " /*  Prompt printed by the shell to the user  */
#define EOF 26
#define RUNNING 1024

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

void readLineInto(char **returnLine) {
  static char line[MAX_STRING_SIZE];
  int charsRead = 0;
  byte bucketNumber = 0;

  char currentCharacter = uart_getc();

  for (; currentCharacter != '\n' && currentCharacter != EOF;
       currentCharacter = uart_getc()) {
    if (currentCharacter == 127) {
      --charsRead;
    } else {
      line[charsRead++] = currentCharacter;
    }
  }
  line[charsRead] = NULL;
  returnLine[bucketNumber] = line;
}

/*
 * 'shell' loops forever, prompting the user for input, then calling a function
 * based on the text read in from the user.
 */
byte shell(char * /*unused*/) {
  byte lastCommandStatus = 0;

  while (true) {
    char *commandLine[64] = {};

    kprintf(PROMPT);
    readLineInto(commandLine);

    unsigned commandCharacterCount = 0;
    char command[1024] = {'\0'};

    char *line = commandLine[0];
    // byte foundCommand = 0;
    while (*line != NULL) {
      if (*line == ' ') {
        if (command[0] != NULL) {
          // ++foundCommand;
          break;
        }
      }
      command[commandCharacterCount] = *line;
      ++commandCharacterCount;
      ++line;
    }
    while (*line != NULL) {
    }

    if (strEquals(command, "hello")) {
      lastCommandStatus =
          builtin_hello(commandLine[0] + commandCharacterCount + 1);
    } else if (strEquals(command, "echo")) {
      lastCommandStatus =
          builtin_echo(commandLine[0] + commandCharacterCount + 1);
    } else if (command[0] != NULL) {
      kprintf("Unknown command: %s\n", command);
    }

    if (lastCommandStatus != 0) {
      kprintf("Command exited with status %d\n", lastCommandStatus);
    }

  }

  return 0;
}
