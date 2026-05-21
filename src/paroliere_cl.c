#include "../hdr/client.h"

client_t client;

void signal_handler(int sig) {
  if (sig == SIGUSR1) {
  }
}

void *receive_thread(void *arg) {
  client_t *client = (client_t *)arg;

  data_t from_server = fill_data("", 0, ' ');

  while (1) {
    pthread_mutex_lock(&client->mutex);
    while (!client->connected) {
      pthread_cond_wait(&client->cond, &client->mutex);
    }
    pthread_mutex_unlock(&client->mutex);

    int retval = receive_data(client->fd, &from_server);
    if (!client->connected) {
      continue;
    }
    if (retval == EINTR) {
      printf("Hai terminato la sessione\n");
      break;
    }
    if (retval == EBADF) {
      pthread_exit(NULL);
    }
    if (retval == 0) {
      printf("\nIl server è stato chiuso\n");
      client->end = true;
      pthread_kill(client->tid, SIGUSR1);
      pthread_exit(NULL);
    }
    if (retval <= 0) {
      pthread_exit(NULL);
    }

    char line[MAX_LINE_SIZE];
    FILE *file;

    pthread_mutex_lock(&client->mutex);

    switch (from_server.type) {
      case MSG_OK:
        // Caso della registrazione
        if (from_server.data[from_server.length - 1] == MSG_REGISTRA_UTENTE) {
          from_server.data[from_server.length - 1] = '\0';
          printf("\n%s", from_server.data);
          receive_time(client->fd, &client->disconnect_time);
          // printf("disconnect : %d\n", client->disconnect_time);
          client->disconnect_time = 20;
          client->registered = true;
          alarm(client->disconnect_time);
        }
        // Caso della bacheca
        else if (from_server.data[from_server.length - 1] == MSG_POST_BACHECA) {
          from_server.data[from_server.length - 1] = '\0';
          printf("\n%s", from_server.data);
        }
        break;
      case MSG_ERR:
        // Caso della registrazione
        if (from_server.data[from_server.length - 1] == MSG_REGISTRA_UTENTE) {
          from_server.data[from_server.length - 1] = '\0';
          printf("\n%s", from_server.data);
          disconnect_client(client);
          client->registered = false;
          printf("\n[PROMPT PAROLIERE]--> ");
          fflush(stdout);
          alarm(0);
          pthread_mutex_unlock(&client->mutex);
          return NULL;
        }
        // Caso della parola
        else if (from_server.data[from_server.length - 1] == MSG_PAROLA) {
          from_server.data[from_server.length - 1] = '\0';
          printf("\n%s", from_server.data);
        }
        // Caso della bacheca
        else if (from_server.data[from_server.length - 1] == MSG_POST_BACHECA) {
          from_server.data[from_server.length - 1] = '\0';
          printf("\n%s", from_server.data);
        }
        break;
      case MSG_MATRICE:
        printf("\n%s", from_server.data);
        break;
      case MSG_TEMPO_PARTITA:
        printf("\n%s", from_server.data);
        break;
      case MSG_TEMPO_ATTESA:
        printf("\n%s", from_server.data);
        break;
      case MSG_PUNTI_PAROLA:
        // Riceve il messaggio con i punti corrispondenti alla parola
        printf("\n%s", from_server.data);
        break;
      case MSG_PUNTI_FINALI:
        client->points_ready = true;
        pthread_mutex_unlock(&client->mutex);
        continue;
        break;
      case MSG_SHOW_BACHECA:
        file = fopen("csv/notice_board.csv", "r");
        if (file == NULL) {
          perror("apertura di un file con fopen");
        }
        printf("\n");
        printf("----- BACHECA -----\n");
        printf("===================\n");
        printf("| Nome, Messaggio |\n");
        printf("===================\n");
        while (fgets(line, sizeof(line), file)) {
          char *name = strtok(line, ",");
          char *message = strtok(NULL, ",\n");
          if (name && message) {
            printf("%s, %s\n", name, message);
          }
        }
        printf("\n");
        fclose(file);
        break;
      default:
        break;
    }

    if (client->points_ready) {
      file = fopen(PATH_SCORER_CSV, "r");
      if (file == NULL) {
        perror("apertura di un file con fopen");
      }
      printf("\n");
      printf("La partita è finita\n\n");
      printf("--------- Classifica ---------\n");
      printf("==============================\n");
      printf("| Posizione, Nome, Punteggio |\n");
      printf("==============================\n");
      int position = 0;
      while (fgets(line, sizeof(line), file)) {
        position++;
        char *name = strtok(line, ",");
        char *score_str = strtok(NULL, ",\n");
        if (name && score_str) {
          printf("\t%d, %s, %s\n", position, name, score_str);
        }
      }
      printf("\n");
      fclose(file);
      client->points_ready = false;
    }

    printf("\n[PROMPT PAROLIERE]--> ");
    fflush(stdout);
    client->prompted = false;
    sleep(1);
    pthread_mutex_unlock(&client->mutex);
  }
  return NULL;
}

void disconnect_client(client_t *client) {
  if (client->connected) {
    close(client->fd);
    client->connected = false;
  }
}

// Controlla input per la registrazione
bool validate_input(char *input) {
  const char legal_char[] = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  if (strlen(input) > MAX_NAME_SIZE) {
    printf("Inserisci un nome più corto, max %d caratteri.\n", MAX_NAME_SIZE);
    return false;
  }
  if (strspn(input, legal_char) != strlen(input)) {
    printf("Inserisci un nome con i caratteri validi. (senza i caratteri speciali)\n");
    return false;
  }
  return true;
}
// Avvia la prompt per registrare un nome valido
void prompt_registration(char *param, client_t *client) {
  char buffer[MAX_NAME_SIZE + 2];

  while (!validate_input(param)) {
    printf("Inserisci un nome valido: ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
      fprintf(stderr, "Errore nella lettura del nome\n");
      return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
    strncpy(param, buffer, MAX_NAME_SIZE);
    param[MAX_NAME_SIZE] = '\0';
  }
}
// Avvia il comando registra_utente
void command_registration(client_t *client, struct sockaddr_in *addr) {
  pthread_create(&client->receive_tid, NULL, receive_thread, client);
  pthread_detach(client->receive_tid);

  if (!connect_client(client, addr)) {
    fprintf(stderr, "Connessione fallita.\n");
    pthread_kill(client->receive_tid, SIGUSR1);
    sleep(1);
    exit(EXIT_FAILURE);
  }

  pthread_cond_signal(&client->cond);

  sleep(1);

  // Invio al server il nome
  data_t to_server = fill_data(client->name, strlen(client->name), MSG_REGISTRA_UTENTE);
  int retval = send_data(client->fd, &to_server);
  client->prompted = true;
  if (retval < 0) {
    client->connected = false;
    client->prompted = false;
    printf("Il server è pieno\n");
    pthread_kill(client->receive_tid, SIGUSR1);
  }
}

// Fa controlli, avvia il comando registra_utente se non è presente nessun errore
void handle_registration(char *param, char *other, client_t *client, struct sockaddr_in *addr) {
  if (client->registered) {
    printf("Sei già registrato.\n");
  } else if (param == NULL) {
    printf("Errore: non hai inserito il nome.\n");
  } else if (other != NULL) {
    printf("Hai inserito troppi argomenti, se hai bisogno di aiuto usa il comando: aiuto.\n");
  } else {
    prompt_registration(param, client);
    strncpy(client->name, param, MAX_NAME_SIZE);
    client->name[MAX_NAME_SIZE] = '\0';
    printf("Nome registrato: %s\n", client->name);
    command_registration(client, addr);
  }
}

// Avvia il comando p
void command_word(client_t *client, const char *word) {
  // Invia la parola al server
  data_t to_server = fill_data(word, strlen(word), MSG_PAROLA);
  send_data(client->fd, &to_server);
}
// Fa controlli, avvia il comando p se non è presente nessun errore
void handle_word(const char *param, const char *other, client_t *client) {
  if (!client->registered) {
    printf("Non sei registrato.\n");
  } else if (!client->connected) {
    printf("Non sei connesso.\n");
  } else if (!param) {
    printf("Errore: non hai inserito la parola.\n");
  } else if (other != NULL) {
    printf("Hai inserito troppi argomenti, se hai bisogno di aiuto usa il comando: aiuto.\n");
  } else {
    command_word(client, param);
    client->prompted = true;
  }
}

// Avvia il comando matrice
void command_matrix(client_t *client) {
  // Invio la richiesta MSG_MATRICE al server
  data_t to_server = fill_data("", 0, MSG_MATRICE);
  send_data(client->fd, &to_server);
}
// Fa controlli, avvia il comando matrice se non è presente nessun errore
void handle_matrix(client_t *client) {
  if (!client->registered) {
    printf("Non sei registrato.\n");
  } else if (!client->connected) {
    printf("Non sei connesso.\n");
  } else {
    command_matrix(client);
    client->prompted = true;
  }
}

// Avvia il comando cancella_utente
void command_delete(client_t *client) {
  data_t to_server = fill_data("", 0, MSG_CANCELLA_UTENTE);
  send_data(client->fd, &to_server);

  printf("Utente %s cancellato.\n", client->name);
  client->registered = false;
  alarm(0);
  pthread_kill(client->receive_tid, SIGUSR1);
  disconnect_client(client);
}
// Fa controlli, avvia il comando cancella_utente se non è presente nessun errore
void handle_delete(client_t *client) {
  if (!client->registered) {
    printf("Non sei registrato.\n");
  } else if (!client->connected) {
    printf("Non sei connesso.\n");
  } else {
    command_delete(client);
  }
}

// Avvia il comando aiuto
void command_help(void) {
  int fd;
  char buffer[BUFFER_SIZE];
  ssize_t n_read;
  SYSC(fd = open("txt/aiuto.txt", O_RDONLY), "errore open aiuto")

  while ((n_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
    SYSC(write(STDOUT_FILENO, buffer, n_read), "errore read")
  }
  printf("\n");
  fflush(stdout);
}

// Avvia il comando fine
void command_end(client_t *client, struct sockaddr_in *addr) {
  if (!client->connected) {
    command_login(client, addr);
  }
  pthread_kill(client->receive_tid, SIGUSR1);
  disconnect_client(client);
  sleep(1);
  printf("Hai terminato la sessione\n");
  exit(EXIT_SUCCESS);
}

// Avvia il comando login_utente
void command_login(client_t *client, struct sockaddr_in *addr) {
  if (!client->connected && connect_client(client, addr)) {
    data_t to_server;
    to_server = fill_data(client->name, strlen(client->name), MSG_LOGIN_UTENTE);
    send_data(client->fd, &to_server);
    printf("\n[PROMPT PAROLIERE]--> ");
  } else {
    fprintf(stderr, "Il server è stato chiuso.\n");
    pthread_kill(client->receive_tid, SIGUSR1);
    sleep(1);
    exit(EXIT_FAILURE);
  }
}
// Fa controlli, avvia il comando login_utente se non è presente nessun errore
void handle_login(const char *command, char *param, client_t *client, struct sockaddr_in *addr) {
  if (client->connected) {
    printf("Sei già connesso\n");
  } else if (param != NULL) {
    printf("%s non accetta argomenti\n", command);
  } else {
    command_login(client, addr);
    client->prompted = true;
  }
}

// Manda al server il messaggio da inserire nella bacheca
void command_post_msg(client_t *client, char *word) {
  client->to_server = fill_data(word, strlen(word), MSG_POST_BACHECA);
  send_data(client->fd, &client->to_server);
}

void handle_post_msg(client_t *client, const char *param, const char *other) {
  if (!client->registered) {
    printf("Non sei registrato.\n");
  } else if (!client->connected) {
    printf("Non sei connesso.\n");
  } else {
    char msg[128 + 1];
    memset(msg, 0, sizeof(msg));

    strcat(msg, param);
    strcat(msg, " ");
    if (other != NULL) {
      strcat(msg, other);
    }

    printf("Ho composto il messaggio : %s\n", msg);
    client->prompted = true;
    command_post_msg(client, msg);
  }
}

// Mostra la bacheca dei messaggi
void command_show_msg(client_t *client) {
  client->prompted = true;
  client->to_server = fill_data("", 0, MSG_SHOW_BACHECA);
  send_data(client->fd, &client->to_server);
}

// Esegue un determinato comando se esiste
void handle_command(const char *command, char *param, char *other, client_t *client, struct sockaddr_in *addr) {
  // Sveglio receive_thread per ricevere la classifica
  client->point_active = true;
  pthread_cond_signal(&client->cond);
  // Comando per registrarsi
  if (strcmp(command, "registra_utente") == 0) {
    handle_registration(param, other, client, addr);
  }
  // Comando per mandare una parola
  else if (strcmp(command, "p") == 0) {
    handle_word(param, other, client);
  }
  // Comando per mandare un messaggio
  else if (strcmp(command, "msg") == 0) {
    handle_post_msg(client, param, other);
  }
  // Comando per vedere la bacheca
  else if (strcmp(command, "show-msg") == 0) {
    command_show_msg(client);
  }
  // Comando per stampare la matrice
  else if (strcmp(command, "matrice") == 0) {
    handle_matrix(client);
  }
  // Comando per cancellare l'utente
  else if (strcmp(command, "cancella_utente") == 0) {
    handle_delete(client);
  }
  // Comando per stampare il manuale dei comandi
  else if (strcmp(command, "aiuto") == 0) {
    command_help();
  }
  // Comando per terminare la sessione
  else if (strcmp(command, "fine") == 0) {
    command_end(client, addr);
  }
  // Comando per fare login dopo la disconnessione
  else if (strcmp(command, "login_utente") == 0) {
    handle_login(command, param, client, addr);
  } else {
    printf("Comando non esistente\n");
  }
}

// Connette il client al server
bool connect_client(client_t *client, struct sockaddr_in *addr) {
  client->fd = socket(AF_INET, SOCK_STREAM, 0);
  if (client->fd < 0) {
    perror("Errore socket");
    return false;
  }
  if (connect(client->fd, (struct sockaddr *)addr, sizeof(*addr)) < 0) {
    close(client->fd);
    return false;
  }
  client->connected = true;
  return true;
}

// Configura host
bool setup_host(const char *hostname, struct in_addr *addr) {
  if (strcmp(hostname, "localhost") == 0) {
    addr->s_addr = htonl(INADDR_LOOPBACK);
    return true;
  }
  return inet_pton(AF_INET, hostname, addr) == 1;
}
// Configura indirizzo
void setup_address(const char *port, const char *hostname, struct sockaddr_in *addr) {
  memset(addr, 0, sizeof(*addr));
  addr->sin_family = AF_INET;

  // Convertire la porta da stringa a intero
  int port_number = atoi(port);
  if (port_number <= 0 || port_number > 65535) {
    fprintf(stderr, "%s non è una porta valida\n", port);
    exit(EXIT_FAILURE);
  }
  addr->sin_port = htons(port_number);

  // Risolve il nome host in un indirizzo IP
  if (!setup_host(hostname, &addr->sin_addr)) {
    fprintf(stderr, "%s indirizzo non valido\n", hostname);
    exit(EXIT_FAILURE);
  }
}

// Disconnette il client dal server per inattività
void handle_alarm(int sig) {
  data_t to_server = fill_data("", 0, MSG_DISCONNECT);
  send_data(client.fd, &to_server);
  disconnect_client(&client);
  client.prompted = true;
  alarm(0);
}
// Configura il gestore del segnale
void setup_alarm(void (*handler)(int)) {
  struct sigaction sa;
  memset(&sa, 0, sizeof(sa));
  sa.sa_handler = handler;
  sa.sa_flags = 0;
  sigemptyset(&sa.sa_mask);
  if (sigaction(SIGALRM, &sa, NULL) == -1) {
    perror("Errore sigaction");
    exit(EXIT_FAILURE);
  }
}

// Prompt del client per usare diversi comandi
void client_prompt(client_t *client, struct sockaddr_in *addr) {
  char buffer[BUFFER_SIZE];

  while (1) {
    pthread_mutex_lock(&client->mutex);
    if (!client->prompted) {
      printf("\n[PROMPT PAROLIERE]--> ");
      fflush(stdout);
    }

    if (client->connected && client->registered) {
      alarm(client->disconnect_time);
    }
    pthread_mutex_unlock(&client->mutex);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
      if (client->end) {
        sleep(1);
        exit(EXIT_SUCCESS);
      }
      continue;
    }

    client->prompted = false;

    pthread_mutex_lock(&client->mutex);

    // Rimuove il newline alla fine dell'input
    buffer[strcspn(buffer, "\n")] = 0;

    // Divide il contenuto del buffer
    char *command = strtok(buffer, " ");
    char *param = strtok(NULL, " ");
    char *other = strtok(NULL, "\0");

    if (!command) {
      printf("Nessun comando inserito.\n");
      continue;
    }

    // printf("Comando: %s, Parametro: %s, Altro: %s\n", command, param ? param : "NULL", other ? other : "NULL");

    handle_command(command, param, other, client, addr);

    fflush(stdout);

    // Pulisce il buffer per sicurezza
    memset(buffer, 0, BUFFER_SIZE);

    pthread_mutex_unlock(&client->mutex);
  }
}

void block_signals(void) {
  sigset_t set;

  sigfillset(&set);
  // sigdelset(&set, SIGQUIT);
  sigdelset(&set, SIGUSR1);
  sigdelset(&set, SIGALRM);

  SYSC(pthread_sigmask(SIG_BLOCK, &set, NULL), "pthread_sigmask");

  struct sigaction sa;
  sa.sa_handler = signal_handler;
  sa.sa_flags = 0;
  sigemptyset(&sa.sa_mask);
  SYSC(sigaction(SIGUSR1, &sa, NULL), "sigaction");
}

int main(int argc, char *argv[]) {
  char err_param[] = "Sintassi : %s nome_server porta_server\n";
  if (argc != 3) {
    printf("numero di parametri non corretto\n");
    printf(err_param, argv[0]);
    exit(EXIT_FAILURE);
  }

  setup_alarm(handle_alarm);
  struct sockaddr_in addr;
  setup_address(argv[2], argv[1], &addr);

  client.tid = pthread_self();
  client.end = false;
  client.registered = false;
  client.connected = false;
  pthread_mutex_init(&client.mutex, NULL);
  pthread_cond_init(&client.cond, NULL);

  block_signals();

  client_prompt(&client, &addr);
  close(client.fd);
  return 0;
}
