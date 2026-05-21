#ifndef GLOBAL_H
#define GLOBAL_H

#define COL 4
#define ROW 4
#define MAX_LETTERS (ROW * COL)
#define MAX_CLIENTS 32
#define BUFFER_SIZE 256
#define MSG_SIZE 128
#define MAX_NAME_SIZE 10
#define WORD_SIZE 16
#define MAX_LINE_SIZE 64

#define PATH_SCORER_CSV "csv/scorer.csv"
#define PAUSE_TIME 60

// PROTOCOLLO DI COMUNICAZIONE
#define MSG_OK 'K'
#define MSG_ERR 'E'
#define MSG_REGISTRA_UTENTE 'R'
#define MSG_MATRICE 'M'
#define MSG_TEMPO_PARTITA 'T'
#define MSG_TEMPO_ATTESA 'A'
#define MSG_PAROLA 'W'
#define MSG_PUNTI_FINALI 'F'
#define MSG_PUNTI_PAROLA 'P'

#define MSG_CANCELLA_UTENTE 'D'
#define MSG_LOGIN_UTENTE 'L'
#define MSG_POST_BACHECA 'H'
#define MSG_SHOW_BACHECA 'S'

#define MSG_DISCONNECT 'Z'

#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define DATA_SIZE 256
typedef struct data {
  char type;
  unsigned int length;
  char data[DATA_SIZE];
} data_t;

data_t fill_data(const char *data, int length, char type);
int receive_data(int fd, data_t *data);
int send_data(int fd, const data_t *data);
void receive_time(int fd, unsigned int *time);
void send_time(int fd, unsigned int *time);

#endif
