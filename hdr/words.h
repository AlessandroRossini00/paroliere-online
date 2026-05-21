#ifndef WORDS_H
#define WORDS_H

#include "../hdr/global.h"

typedef struct word {
  char *name;
  struct word *next;
} word_t;

typedef struct words {
  word_t *head;
  word_t *tail;
} words_t;

// Inizializza le parole
words_t *init_words(void);

// Crea una nuova parola
word_t *create_word(const char *name);

// Inserisce una nuova parola alla fine della lista
void insert_word(words_t *words, const char *name);

// Cerca una determinata parola nella lista
bool search_word(words_t *words, const char *name);

// Libera la memoria della lista
void free_words(words_t *words);

// Stampa le parole
void print_words(words_t *words);

#endif
