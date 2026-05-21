#include "../hdr/scorer.h"

// Inizializza la lista dei punteggi
scores_t* init_scores(void) {
  scores_t* scores = (scores_t*)malloc(sizeof(scores_t));
  if (scores == NULL) {
    fprintf(stderr, "Fallita allocazione di memoria per scores_t\n");
    return NULL;
  }
  scores->head = scores->tail = NULL;
  pthread_mutex_init(&scores->mutex, NULL);
  return scores;
}

// Inserisce il punteggio e il nome in modo ordinato nella coda
void insert_score(scores_t* scores, unsigned int score, char* name) {
  pthread_mutex_lock(&scores->mutex);

  score_t* new_score = (score_t*)malloc(sizeof(score_t));
  if (new_score == NULL) {
    fprintf(stderr, "Fallita allocazione di memoria per score_t\n");
    pthread_mutex_unlock(&scores->mutex);
    return;
  }

  new_score->point = score;
  strncpy(new_score->name, name, MAX_NAME_SIZE);
  new_score->name[MAX_NAME_SIZE] = '\0';
  new_score->next = NULL;

  if (scores->head == NULL || score > scores->head->point) {
    new_score->next = scores->head;
    scores->head = new_score;
    if (scores->tail == NULL) {
      scores->tail = new_score;
    }
  } else {
    score_t* current = scores->head;
    while (current->next != NULL && current->next->point >= score) {
      current = current->next;
    }
    new_score->next = current->next;
    current->next = new_score;
    if (current->next == NULL) {
      scores->tail = new_score;
    }
  }

  pthread_mutex_unlock(&scores->mutex);
}

// Stampa la lista dei punteggi
void print_scores(scores_t* scores) {
  pthread_mutex_lock(&scores->mutex);

  score_t* current = scores->head;
  while (current != NULL) {
    printf("Nome: %s, Punteggio: %u\n", current->name, current->point);
    current = current->next;
  }

  pthread_mutex_unlock(&scores->mutex);
}

// Rimuove l'elemento con il punteggio più alto nella coda
int remove_score(scores_t* scores, score_t* removed_score) {
  pthread_mutex_lock(&scores->mutex);

  if (scores->head == NULL) {
    pthread_mutex_unlock(&scores->mutex);
    return 0;  // Lista vuota, nessun elemento da rimuovere
  }

  score_t* to_remove = scores->head;
  *removed_score = *to_remove;  // Copia i dati nel punteggio rimosso
  scores->head = scores->head->next;
  if (scores->head == NULL) {
    scores->tail = NULL;
  }
  free(to_remove);

  pthread_mutex_unlock(&scores->mutex);
  return 1;  // Successo
}

// Libera la memoria allocata dei punteggi
void free_scores(scores_t* scores) {
  pthread_mutex_lock(&scores->mutex);

  score_t* current = scores->head;
  score_t* next;

  while (current != NULL) {
    next = current->next;
    free(current);
    current = next;
  }

  pthread_mutex_unlock(&scores->mutex);
  pthread_mutex_destroy(&scores->mutex);
  free(scores);
}
