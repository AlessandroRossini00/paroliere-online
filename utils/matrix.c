#include "../hdr/matrix.h"

// Controlla il carattere
bool validate_char(char c) {
  return isalpha(c) && isupper(c) && !strchr("JKWXY", c);
}

// Inserisce nella matrice i caratteri letti su una riga del file
int read_matrix_line(char matrix[ROW][COL], FILE *file) {
  char line[MAX_LINE_SIZE];

  if (fgets(line, MAX_LINE_SIZE, file) == NULL) {
    return -1;
  }

  int k = 0, len = 0;
  for (int i = 0; i < ROW; i++) {
    for (int j = 0; j < COL; j++) {
      // Controlla Qu
      if (line[k] == 'Q' && line[k + 1] == 'u') {
        matrix[i][j] = 'q';
        k += 2;
      }
      // Controlla il carattere
      else if (validate_char(line[k])) {
        matrix[i][j] = tolower(line[k]);
        k++;
      } else {
        return 0;
      }
      len++;
      // Salta il carattere spazio
      k++;
      printf("%c ", matrix[i][j]);
    }
  }
  printf("\nFilled matrix cells: %d\n", len);
  return len == MAX_LETTERS;
}

// Cerca la presenza della parola partendo dal primo carattere dato
bool search_matrix_word(char matrix[ROW][COL], int x, int y, char *word, int index, int len_word, bool used[ROW][COL], unsigned int *score) {
  // Caso base
  if (index == len_word)
    return true;
  // Controlla i limiti della matrice, la corrispondenza del carattere e se il carattere è stato già usato
  if (x < 0 || x >= ROW || y < 0 || y >= COL || matrix[x][y] != word[index] || used[x][y])
    return false;
  // Gestione della sequenza 'qu'
  if (matrix[x][y] == 'q' && word[index] == 'q') {
    if (index + 1 < len_word && word[index + 1] == 'u') {
      index++;
    } else {
      return false;
    }
  }
  (*score)++;
  used[x][y] = true;
  // Visita tutte le 4 direzioni
  static const int direction_x[] = {-1, 1, 0, 0};
  static const int direction_y[] = {0, 0, -1, 1};
  for (int i = 0; i < 4; i++) {
    if (search_matrix_word(matrix, x + direction_x[i], y + direction_y[i], word, index + 1, len_word, used, score)) {
      return true;
    }
  }
  (*score)--;
  used[x][y] = false;
  return false;
}

// Controlla se esiste una parola valida nella matrice
bool validate_matrix_word(char matrix[ROW][COL], char *word, unsigned int *score) {
  bool used[ROW][COL] = {false};
  int len_word = strlen(word);
  for (int i = 0; i < ROW; i++) {
    for (int j = 0; j < COL; j++) {
      if (search_matrix_word(matrix, i, j, word, 0, len_word, used, score)) {
        return true;
      }
    }
  }
  return false;
}

// Trasforma la matrice in una stringa
void sprint_matrix(char matrix[ROW][COL], char str[MSG_SIZE]) {
  memset(str, 0, MSG_SIZE);
  char tmp[10];
  strcat(str, "\n\t\t");
  for (int i = 0; i < ROW; i++) {
    for (int j = 0; j < COL; j++) {
      if (matrix[i][j] == 'q') {
        strcat(str, "Qu ");
        printf("Qu ");
      } else {
        sprintf(tmp, "%c  ", toupper(matrix[i][j]));
        strcat(str, tmp);
        // strcat(str, "  ");
        printf("%c  ", toupper(matrix[i][j]));
      }
    }
    printf("\n");
    strcat(str, "\n\t\t");
  }
}

// Crea una matrice casuale
void random_matrix(char matrix[ROW][COL]) {
  for (int i = 0; i < ROW; i++) {
    for (int j = 0; j < COL; j++) {
      char c = 'a';
      c += rand() % 26;
      while (strchr("jkwxy", c)) {
        c = 'a';
        c += rand() % 26;
      }
      matrix[i][j] = c;
    }
  }
}

// Riempie la matrice di un valore dato
void fill_matrix(char matrix[ROW][COL], int val) {
  for (int i = 0; i < ROW; i++) {
    for (int j = 0; j < COL; j++) {
      matrix[i][j] = val;
    }
  }
}

// Inizializza una matrice
matrix_t *init_matrix(void) {
  matrix_t *matrix = (matrix_t *)malloc(sizeof(matrix_t));
  if (matrix == NULL) {
    perror("Fallita allocazione di memoria per matrix_t");
    exit(EXIT_FAILURE);
  }
  matrix->next = NULL;
  return matrix;
}

// Inizializza la struttura delle matrici
matrices_t *init_matrices(void) {
  matrices_t *matrices = (matrices_t *)malloc(sizeof(matrices_t));
  if (matrices == NULL) {
    perror("Fallita allocazione di memoria per matrices_t");
    exit(EXIT_FAILURE);
  }
  matrices->current = 0;
  matrices->length = 0;
  matrices->head = NULL;
  return matrices;
}

// Inserisce la matrice nella coda delle matrici
void insert_matrix(matrices_t *matrices, matrix_t *matrix) {
  if (matrices->head == NULL) {
    matrices->head = matrix;
    matrices->length++;
    return;
  }
  matrix_t *curr = matrices->head;
  while (curr->next != NULL) {
    curr = curr->next;
  }
  curr->next = matrix;
  matrices->length++;
}

// Estrae ed elimina la matrice dalla testa delle matrici
void extract_matrix(matrices_t *matrices) {
  if (matrices->head == NULL) {
    printf("La lista delle matrici è vuota\n");
    return;
  }

  matrix_t *matrix = matrices->head;
  matrices->head = matrices->head->next;
  matrices->length--;

  free(matrix);
}

// Riempie la coda di matrici con delle matrici
bool fill_matrices(matrices_t *matrices, char *filename, int max) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Fallita apertura del file in fill_matrices");
    return false;
  }

  int retval;
  while (matrices->length < max && !feof(file)) {
    matrix_t *matrix = init_matrix();
    retval = read_matrix_line(matrix->data, file);
    if (retval == 0) {
      free(matrix);
    } else if (retval == -1) {
      break;
    } else {
      insert_matrix(matrices, matrix);
    }
  }

  fclose(file);
  return true;
}

// Genera la prossima matrice oppure una randomica
void generate_matrix(matrices_t *matrices) {
  if (matrices == NULL) {
    return;
  }
  if (matrices->head != NULL) {
    extract_matrix(matrices);
  }
  if (matrices->length == 0) {
    matrix_t *matrix = init_matrix();
    insert_matrix(matrices, matrix);
    random_matrix(matrices->head->data);
  }
}

// Libera la memoria allocata delle matrici
void free_matrices(matrices_t *matrices) {
  matrix_t *current = matrices->head;
  matrix_t *next;

  while (current != NULL) {
    next = current->next;
    free(current);
    current = next;
  }

  free(matrices);
}
