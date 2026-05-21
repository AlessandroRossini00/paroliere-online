#ifndef NOTICE_BOARD_H
#define NOTICE_BOARD_H

#include "../hdr/global.h"

#define MAX_MESSAGES_SIZE 8
#define MAX_TEXT_SIZE 128

typedef struct {
  char name[MAX_NAME_SIZE + 1];
  char text[MAX_TEXT_SIZE + 1];
} message_t;

typedef struct notice_board {
  message_t messages[MAX_MESSAGES_SIZE];
  int head;
  int tail;
  int size;
  pthread_mutex_t mutex;
} notice_board_t;

notice_board_t* init_notice_board(void);
bool insert_message(notice_board_t* nb, const char* name, const char* text);
bool remove_message(notice_board_t* nb, message_t* msg);
void print_messages(notice_board_t* nb, const char* filename);
void free_notice_board(notice_board_t* nb);

#endif