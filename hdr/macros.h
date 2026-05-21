#ifndef MACROS_H
#define MACROS_H

#define SYSC(command, message) \
  if ((command) == -1) {       \
    perror(message);           \
    exit(errno);               \
  }

#define SYSCN(command, message) \
  if ((command) == NULL) {      \
    perror(message);            \
    exit(errno);                \
  }

#define SYSCT(command, message) \
  if ((command) == -1) {        \
    perror(message);            \
    exit(EXIT_FAILURE);         \
  }

#endif
