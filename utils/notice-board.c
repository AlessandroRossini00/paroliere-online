#include "../hdr/notice-board.h"

// Inizializza la bacheca
notice_board_t* init_notice_board(void) {
  notice_board_t* nb = (notice_board_t*)malloc(sizeof(notice_board_t));
  if (nb == NULL) {
    fprintf(stderr, "Fallita allocazione di memoria per notice_board_t\n");
    return NULL;
  }
  memset(nb->messages, 0, sizeof(nb->messages));
  nb->head = 0;
  nb->tail = 0;
  nb->size = 0;
  pthread_mutex_init(&nb->mutex, NULL);
  return nb;
}

// Inserisce un messaggio nella coda della bacheca
bool insert_message(notice_board_t* nb, const char* name, const char* text) {
  pthread_mutex_lock(&nb->mutex);
  if (nb == NULL || name == NULL || text == NULL) {
    fprintf(stderr, "Parametro nullo passato a insert_message\n");
    pthread_mutex_unlock(&nb->mutex);
    return false;
  }

  if (nb->size == MAX_MESSAGES_SIZE) {
    printf("La coda è piena\n");
    pthread_mutex_unlock(&nb->mutex);
    return false;
  }

  if (name) {
    printf("bacheca name : %s", name);
    strncpy(nb->messages[nb->tail].name, name, MAX_NAME_SIZE);
    nb->messages[nb->tail].name[MAX_NAME_SIZE] = '\0';
  }

  if (text) {
    printf("bacheca messaggio : %s", text);
    strncpy(nb->messages[nb->tail].text, text, MAX_TEXT_SIZE);
    nb->messages[nb->tail].text[MAX_TEXT_SIZE] = '\0';
  }

  nb->tail = (nb->tail + 1) % MAX_MESSAGES_SIZE;
  nb->size++;

  pthread_mutex_unlock(&nb->mutex);
  return true;
}

// Rimuove un messaggio dalla testa della bacheca
bool remove_message(notice_board_t* nb, message_t* msg) {
  if (nb == NULL || msg == NULL) {
    fprintf(stderr, "Parametro nullo passato a insert_message\n");
    return false;
  }

  pthread_mutex_lock(&nb->mutex);

  if (nb->size == 0) {
    printf("La coda è vuota\n");
    pthread_mutex_unlock(&nb->mutex);
    return false;
  }

  *msg = nb->messages[nb->head];
  nb->head = (nb->head + 1) % MAX_MESSAGES_SIZE;
  nb->size--;

  pthread_mutex_unlock(&nb->mutex);
  return true;
}

// Stampa i messaggi della bacheca
void print_messages(notice_board_t* nb, const char* filename) {
  pthread_mutex_lock(&nb->mutex);

  if (nb->size == 0) {
    printf("Non ci sono messaggi.\n");
    pthread_mutex_unlock(&nb->mutex);
    return;
  }

  FILE* file = fopen(filename, "w");
  if (file == NULL) {
    perror("apertura file in print_messages");
    return;
  }

  int i = nb->head;
  int count = 0;
  while (count < nb->size) {
    fprintf(file, "%s,%s\n", nb->messages[i].name, nb->messages[i].text);
    printf("%s,%s\n", nb->messages[i].name, nb->messages[i].text);
    i = (i + 1) % MAX_MESSAGES_SIZE;
    count++;
  }
  fclose(file);
  pthread_mutex_unlock(&nb->mutex);
}

// Libera la memoria allocata per la bacheca
void free_notice_board(notice_board_t* nb) {
  pthread_mutex_destroy(&nb->mutex);
  if (nb) {
    free(nb);
    nb = NULL;
  }
}
