#ifndef DICTIONARY_H
#define DICTIONARY_H

#include "../hdr/global.h"

#define ALPHABET_SIZE 21
#define MAX_WORD_SIZE 128

typedef struct trie {
  struct trie *children[ALPHABET_SIZE];
  bool end_of_word;
} trie_t;

bool validate_trie_word(trie_t *root, const char *word);
void free_trie(trie_t *root);
trie_t *from_dictionary_to_trie(const char *filename);

#endif
