#ifndef SCORER_H
#define SCORER_H

// DA AGGIUSTARE
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../hdr/global.h"

typedef struct score {
  unsigned int point;
  char name[MAX_NAME_SIZE + 1];
  struct score* next;
} score_t;

typedef struct scores {
  score_t* head;
  score_t* tail;
  pthread_mutex_t mutex;
} scores_t;

scores_t* init_scores(void);
void insert_score(scores_t* scores, unsigned int score, char* name);
void print_scores(scores_t* scores);
int remove_score(scores_t* scores, score_t* removed_score);
void free_scores(scores_t* scores);

#endif