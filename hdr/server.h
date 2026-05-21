#ifndef SERVER_H
#define SERVER_H

#include <arpa/inet.h>
#include <getopt.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include "../hdr/dictionary.h"
#include "../hdr/global.h"
#include "../hdr/macros.h"
#include "../hdr/matrix.h"
#include "../hdr/notice-board.h"
#include "../hdr/players.h"
#include "../hdr/scorer.h"
#include "../hdr/words.h"

typedef struct log {
  FILE *file;
  pthread_mutex_t mutex;
} log_t;

typedef struct server {
  pthread_t tid;
  int fd;
  unsigned int curr_time;
  unsigned int limit_time;
  unsigned int disconnect_time;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
  bool scorer_active;
  bool newgame_active;
  bool paused;
  bool active;
  matrices_t *matrices;
  players_t *players;
  trie_t *dictionary;
  scores_t *scores;
  notice_board_t *notice_board;
  log_t *log;
} server_t;

typedef struct client {
  player_t *player;
  bool sender_active;
  bool terminate_sender;
  bool connected;
  int fd;
  pthread_t tid;
  data_t from_client;
  data_t to_client;
} client_t;

typedef struct clients {
  unsigned int num_online;
  client_t client[MAX_CLIENTS];
  pthread_mutex_t mutex;
} clients_t;

typedef struct client_thread_arg {
  client_t *client;
  clients_t *clients;
  server_t *server;
} client_thread_arg_t;

void setup_server_socket(server_t *server, const char *port, const char *ip);
void block_signals(void);
void *signal_handler_thread(void *arg);

#endif
