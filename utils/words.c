#include "../hdr/words.h"

// Inizializza la lista delle parole
words_t *init_words(void) {
  words_t *words = (words_t *)malloc(sizeof(words_t));
  if (words == NULL) {
    fprintf(stderr, "Fallita allocazione di memoria per words_t\n");
    return NULL;
  }
  words->head = NULL;
  words->tail = NULL;
  return words;
}

// Crea una nuova parola
word_t *create_word(const char *name) {
  word_t *new_word = (word_t *)malloc(sizeof(word_t));
  if (!new_word) {
    fprintf(stderr, "Fallita allocazione di memoria per word_t\n");
    return NULL;
  }
  new_word->name = strdup(name);
  new_word->next = NULL;
  return new_word;
}

// Inserisce una nuova parola alla fine della lista
void insert_word(words_t *words, const char *name) {
  word_t *new_word = create_word(name);
  if (words->tail == NULL) {
    words->head = new_word;
    words->tail = new_word;
  } else {
    words->tail->next = new_word;
    words->tail = new_word;
  }
}

// Cerca una determinata parola nella lista
bool search_word(words_t *words, const char *name) {
  word_t *current = words->head;
  while (current != NULL) {
    if (strcmp(current->name, name) == 0) {
      return true;
    }
    current = current->next;
  }
  return false;
}

// Libera la memoria allocata per le parole
void free_words(words_t *words) {
  word_t *current = words->head;
  word_t *next;
  while (current != NULL) {
    next = current->next;
    free(current->name);
    free(current);
    current = next;
  }
  free(words);
}

// Stampa le parole
void print_words(words_t *words) {
  word_t *current = words->head;
  while (current != NULL) {
    printf("%s -> ", current->name);
    current = current->next;
  }
  printf("NULL\n");
}
