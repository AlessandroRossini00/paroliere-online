#ifndef MATRIX_H
#define MATRIX_H

#include "../hdr/global.h"

// Controlla il carattere
bool validate_char(char c);

// Inserisce nella matrice i caratteri letti su una riga del file
int read_matrix_line(char matrix[ROW][COL], FILE *file);

// Cerca la presenza della parola partendo dal primo carattere dato
bool search_matrix_word(char matrix[ROW][COL], int x, int y, char *word, int index, int len_word, bool used[ROW][COL], unsigned int *score);

// Controlla se esiste una parola valida nella matrice
bool validate_matrix_word(char matrix[ROW][COL], char *word, unsigned int *score);

// Stampo la matrice
void sprint_matrix(char matrix[ROW][COL], char str[MSG_SIZE]);

// Crea una matrice casuale
void random_matrix(char matrix[ROW][COL]);

// Riempie la matrice di un valore dato
void fill_matrix(char matrix[ROW][COL], int val);

typedef struct matrix {
  char data[ROW][COL];
  struct matrix *next;
} matrix_t;

typedef struct matrices {
  int current;
  int length;
  matrix_t *head;
} matrices_t;

#define MAX_MATRICES 20

matrix_t *init_matrix(void);
matrices_t *init_matrices(void);
void insert_matrix(matrices_t *matrices, matrix_t *matrix);
void extract_matrix(matrices_t *matrices);
bool fill_matrices(matrices_t *matrices, char *filename, int max);
void generate_matrix(matrices_t *matrices);
void free_matrices(matrices_t *matrices);
#endif
