#ifndef PLAYERS_H
#define PLAYERS_H

#include "../hdr/dictionary.h"
#include "../hdr/global.h"
#include "../hdr/words.h"

typedef struct player {
  char name[MAX_NAME_SIZE + 1];
  int score;
  bool connected;
  words_t *words;
  struct player *next;
} player_t;

typedef struct players {
  pthread_mutex_t mutex;
  player_t *head;
  player_t *tail;
} players_t;

players_t *init_players(void);
player_t *add_player(players_t *p, char *name);
bool delete_player(players_t *p, char *name);
player_t *search_player(players_t *p, const char *name);
void print_players(players_t *p);
void reset_players(players_t *players);
void free_players(players_t *p);

#endif
