#include "../hdr/dictionary.h"

// Crea un nuovo nodo Trie
trie_t *create_trie(void) {
  trie_t *t = (trie_t *)malloc(sizeof(trie_t));
  if (t == NULL) {
    fprintf(stderr, "Fallita allocazione di memoria per trie_t\n");
    return NULL;
  }
  t->end_of_word = false;
  for (int i = 0; i < ALPHABET_SIZE; i++) {
    t->children[i] = NULL;
  }
  return t;
}

// Calcola indice di un carattere in modo da posizionarlo nella Trie
int get_index(char ch) {
  if (ch < 'a' || ch > 'z') {
    return -1;
  }
  int index = ch - 'a';
  if (ch > 'j')
    index--;
  if (ch > 'k')
    index--;
  if (ch > 'w')
    index--;
  if (ch > 'x')
    index--;
  if (ch > 'y')
    index--;
  return index;
}

// Inserisce la parola nella Trie
void insert_trie_word(trie_t *root, const char *word) {
  trie_t *t = root;
  while (*word) {
    int i = get_index(*word);
    // Salta il carattere non valido o escluso
    if (i == -1) {
      word++;
      continue;
    }

    if (!t->children[i]) {
      t->children[i] = create_trie();
    }

    t = t->children[i];
    word++;
  }
  t->end_of_word = true;
}

// Cerca la parola nella Trie
bool validate_trie_word(trie_t *root, const char *word) {
  trie_t *t = root;
  while (*word) {
    int i = get_index(*word);
    // Nodo non esistente per il carattere
    if (i == -1 || !t->children[i]) {
      return false;
    }

    t = t->children[i];
    printf("Visiting '%c', end_of_word: %d\n", *word, t->end_of_word);
    word++;
  }
  printf("Final node, is end_of_word? %d\n", t->end_of_word);
  return (t != NULL && t->end_of_word);
}

// Libera la memoria di Trie
void free_trie(trie_t *root) {
  // Caso base
  if (root == NULL)
    return;
  // Visita tutti i nodi
  for (int i = 0; i < ALPHABET_SIZE; i++) {
    if (root->children[i] != NULL) {
      free_trie(root->children[i]);
    }
  }
  free(root);
}

// Legge le parole del dizionario e le mette nella Trie
trie_t *from_dictionary_to_trie(const char *filename) {
  char dictionary_word[MAX_WORD_SIZE];
  trie_t *root = create_trie();
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("apertura del dizionario con from_dictionary_to_trie");
    return NULL;
  }

  while (fgets(dictionary_word, sizeof(dictionary_word), file)) {
    dictionary_word[strlen(dictionary_word)] = '\0';
    if (strpbrk(dictionary_word, "jkwyx") != NULL) {
      continue;
    }
    insert_trie_word(root, dictionary_word);
  }
  fclose(file);
  return root;
}
