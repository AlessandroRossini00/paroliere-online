#include "../hdr/players.h"

// Inizializza la lista dei giocatori
players_t *init_players(void) {
  players_t *players = (players_t *)malloc(sizeof(players_t));
  if (players == NULL) {
    fprintf(stderr, "Fallita allocazione di memoria per players_t\n");
    return NULL;
  }
  players->head = NULL;
  players->tail = NULL;
  pthread_mutex_init(&players->mutex, NULL);
  return players;
}

// Aggiunge un giocatore alla coda
player_t *add_player(players_t *p, char *name) {
  if (p == NULL || name == NULL) {
    fprintf(stderr, "Parametro non valido passato a add_player\n");
    return NULL;
  }

  // Verifica la lunghezza del nome
  if (strlen(name) > MAX_NAME_SIZE) {
    fprintf(stderr, "Il nome del giocatore è troppo lungo\n");
    return NULL;
  }

  // Alloca spazio per il giocatore
  player_t *new_player = (player_t *)malloc(sizeof(player_t));
  if (!new_player) {
    fprintf(stderr, "Fallita allocazione di memoria per player_t\n");
    return NULL;
  }

  // Inizializza la coda delle parole
  new_player->words = init_words();
  if (new_player->words == NULL) {
    fprintf(stderr, "Fallita inizializzazione delle parole per il giocatore\n");
    free(new_player);
    return NULL;
  }

  new_player->score = 0;
  strncpy(new_player->name, name, MAX_NAME_SIZE);
  new_player->name[MAX_NAME_SIZE] = '\0';
  new_player->connected = true;
  new_player->next = NULL;

  // Inserisce il giocatore
  pthread_mutex_lock(&p->mutex);
  if (p->tail == NULL) {
    p->head = p->tail = new_player;
  } else {
    p->tail->next = new_player;
    p->tail = new_player;
  }
  pthread_mutex_unlock(&p->mutex);
  return new_player;
}

// Rimuove un giocatore specifico dalla coda
bool delete_player(players_t *p, char *name) {
  pthread_mutex_lock(&p->mutex);
  if (p == NULL || name == NULL) {
    fprintf(stderr, "Parametro nullo passato a delete_player\n");
    return false;
  }

  if (p->head == NULL) {
    printf("Non posso eliminare nessun giocatore perchè la coda é vuota.\n");
    pthread_mutex_unlock(&p->mutex);
    return false;
  }

  player_t *curr = p->head;
  player_t *prec = NULL;
  // Cerca il giocatore e se lo trova lo cancella
  while (curr != NULL) {
    if (curr->name != NULL && strcmp(curr->name, name) == 0) {
      if (prec == NULL) {
        p->head = curr->next;
      } else {
        prec->next = curr->next;
      }

      if (curr->next == NULL) {
        p->tail = prec;
      }
      free_words(curr->words);
      curr->words = NULL;

      free(curr);
      curr = NULL;

      pthread_mutex_unlock(&p->mutex);
      return true;
    }
    prec = curr;
    curr = curr->next;
  }
  printf("Non ho trovato il giocatore nella lista dei giocatori\n");
  pthread_mutex_unlock(&p->mutex);
  return false;
}

// Cerca un giocatore specifico
player_t *search_player(players_t *p, const char *name) {
  pthread_mutex_lock(&p->mutex);
  if (p == NULL || name == NULL) {
    fprintf(stderr, "Parametro nullo passato a search_player\n");
    return NULL;
  }

  player_t *temp = p->head;
  while (temp != NULL) {
    if (temp->name != NULL && strcmp(temp->name, name) == 0) {
      pthread_mutex_unlock(&p->mutex);
      return temp;
    }
    temp = temp->next;
  }
  pthread_mutex_unlock(&p->mutex);
  return NULL;
}

// Stampa le informazioni dei giocatori della coda
void print_players(players_t *p) {
  player_t *temp = p->head;
  while (temp != NULL) {
    printf("%d | ", temp->score);
    printf("%d | ", temp->connected);
    printf("%s\n", temp->name);
    fflush(stdout);
    temp = temp->next;
  }
  printf("\n");
}

// Reimposta le statistiche dei giocatori
void reset_players(players_t *players) {
  pthread_mutex_lock(&players->mutex);
  player_t *player = players->head;
  while (player != NULL) {
    player->score = 0;
    free_words(player->words);
    player->words = init_words();
    player = player->next;
  }
  pthread_mutex_unlock(&players->mutex);
}

// Libera la memoria allocata per i giocatori
void free_players(players_t *p) {
  pthread_mutex_lock(&p->mutex);

  player_t *curr = p->head;
  player_t *next;

  while (curr != NULL) {
    next = curr->next;
    free_words(curr->words);
    free(curr);
    curr = next;
  }

  pthread_mutex_unlock(&p->mutex);
  pthread_mutex_destroy(&p->mutex);
  free(p);
}
