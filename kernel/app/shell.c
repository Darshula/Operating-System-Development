#include "shell.h"
#include "bareio.h"
#include "barelib.h"
#include "thread.h"

#define PROMPT "bareOS$ " // Prompt printed by the shell to the user
#define EOF 26
#define RUNNING 1024

#define MAX_STRING_SIZE 1024

byte countDigits(int64 number) {
  if (number == 0) {
    return 1;
  }
  int digits = 0;
  while (number) {
    number /= 10;
    ++digits;
  }
  return digits;
}

int readLineInto(char *returnLine) {
  int charsRead = 0;

  char currentCharacter = uart_getc();

  for (; currentCharacter != '\n' && currentCharacter != EOF;
       currentCharacter = uart_getc()) {
    if (currentCharacter == 127) {
      --charsRead;
    } else {
      returnLine[charsRead++] = currentCharacter;
    }
  }
  returnLine[charsRead] = NULL;
  return charsRead;
}

void substituteValuesIntoString(char *commandLine, int lineSize,
                                byte lastCommandStatus) {
  char overflowWindow[2] = {};
  byte hasOverflown = 0;
  for (int i = 0, j = 0; i < lineSize + 1; ++i, ++j) {
    if (commandLine[i] == '$') {
      if (commandLine[i + 1] == '?') {
        j = i;
        ++i;

        byte lastCommandStatusLength = countDigits(lastCommandStatus);

        switch (lastCommandStatusLength) {
        case 3:
          hasOverflown = 1;
          commandLine[j] = '0' + (lastCommandStatus / 100);
          ++lineSize;
          ++j;
        case 2:
          commandLine[j] = '0' + (lastCommandStatus / 10) % 10;
          ++j;
        case 1:
          if (hasOverflown) {
            overflowWindow[0] = commandLine[j];
            i += 1;
          } else {
            --lineSize;
          }
          commandLine[j] = '0' + lastCommandStatus % 10;
          ++i;
          ++j;
          break;
        default:
          break;
        }
      }
    }
    if (hasOverflown) {
      overflowWindow[1] = overflowWindow[0];
      overflowWindow[0] = commandLine[i];
      commandLine[j] = overflowWindow[1];
    } else {
      commandLine[j] = commandLine[i];
    }
  }
  commandLine[lineSize] = '\0';
}

// /*
//  * 'shell' loops forever, prompting the user for input, then calling a function
//  * based on the text read in from the user.
//  */
byte shell(char * /*unused*/) {
  byte lastCommandStatus = 0;

  while (true) {
    char commandLine[MAX_STRING_SIZE] = {};

    kprintf(PROMPT);

    const int lineSize = readLineInto(&commandLine[0]);

    substituteValuesIntoString(&commandLine[0], lineSize, lastCommandStatus);

    const byte commandsCount = 2;
    const byte commandLengths[2] = {5, 4};
    const char *commands[2] = {"hello", "echo"};

    byte commandToExecute = commandsCount + 1;

    for (byte i = 0; i < commandsCount; ++i) {
      byte commandFound = 0;
      for (byte j = 0; j < commandLengths[i]; ++j) {
        if (commandLine[j] != commands[i][j]) {
          if (commands[i][j] == '\0') {
          }
          commandFound = 0;
          break;
        }
        commandFound = 1;
      }
      if (commandFound && (commandLine[commandLengths[i]] == ' ' ||
                           commandLine[commandLengths[i]] == '\0')) {
        commandToExecute = i;
        break;
      }
    }

    lastCommandStatus = 0;

    switch (commandToExecute) {
    case 0:
      int32 hello_thread = create_thread(&builtin_hello, commandLine, lineSize);
      resume_thread(hello_thread);
      lastCommandStatus = join_thread(hello_thread);
      break;
    case 1:
      int32 echo_thread = create_thread(&builtin_echo, commandLine, lineSize);
      resume_thread(echo_thread);
      lastCommandStatus = join_thread(echo_thread);
      // newThreadProcess(&builtin_echo, commandLine, lineSize);
      break;
    default:
      kprintf("Unknown command\n");
    }
  }
  return 0;
}
