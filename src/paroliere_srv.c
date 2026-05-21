#include "../hdr/server.h"

// Inizializza il file del log
log_t *init_log(char *filename) {
  log_t *log = (log_t *)malloc(sizeof(log_t));
  if (log == NULL) {
    perror("Fallita allocazione di memoria per init_log");
    return NULL;
  }
  // Cancella il contenuto del file
  FILE *file = fopen(filename, "w");
  if (file == NULL) {
    perror("Fallita apertura del file in init_log");
    return NULL;
  }
  fclose(file);

  // Inizializza il file
  log->file = fopen(filename, "a");
  if (log->file == NULL) {
    perror("Fallita apertura del file in init_log");
    return NULL;
  }
  pthread_mutex_init(&log->mutex, NULL);
  return log;
}

// Scrivi sul file dei log
void write_log(log_t *log, const char *username, const char *level, const char *message) {
  pthread_mutex_lock(&log->mutex);

  if (log->file == NULL) {
    fprintf(stderr, "File log non aperto\n");
    pthread_mutex_unlock(&log->mutex);
    return;
  }

  // Ottiene il tempo attuale.
  time_t now = time(NULL);
  char *time_str = ctime(&now);
  time_str[strlen(time_str) - 1] = '\0';

  // Scrive nel file CSV.
  fprintf(log->file, "%s,%s,%s,\"%s\"\n", time_str, username, level, message);
  fflush(log->file);

  pthread_mutex_unlock(&log->mutex);
}

// Libera la memoria allocata
void free_log(log_t *log) {
  pthread_mutex_destroy(&log->mutex);
  fclose(log->file);
  free(log);
}

// Libera tutta la memorira allocata
void clean_allocated_memory(server_t *server) {
  if (server->players) {
    free_players(server->players);
  }
  if (server->scores) {
    free_scores(server->scores);
  }
  if (server->dictionary) {
    free_trie(server->dictionary);
  }
  if (server->matrices) {
    free_matrices(server->matrices);
  }
  if (server->notice_board) {
    free_notice_board(server->notice_board);
  }
  if (server->log) {
    free_log(server->log);
  }
}

void handle_arguments(int argc, char *argv[], server_t *server) {
  struct option long_options[] = {
      {"matrici", required_argument, 0, 'm'},
      {"durata", required_argument, 0, 'd'},
      {"seed", required_argument, 0, 's'},
      {"diz", required_argument, 0, 'z'},
      {"disconnetti-dopo", required_argument, 0, 'k'},
      {0, 0, 0, 0}};

  unsigned int seed = 0;

  int opt, option_index = 0;

  bool matrix_flag = true;
  bool seed_flag = true;
  bool dictionary_flag = true;

  while ((opt = getopt_long(argc, argv, "m:d:s:z:", long_options, &option_index)) != -1) {
    switch (opt) {
      case 'm':
        matrix_flag = false;
        if (optarg) {
          printf("Matrici: %s\n", optarg);
          printf("--%s: %s\n", long_options[option_index].name, optarg);

          if (!fill_matrices(server->matrices, optarg, MAX_MATRICES)) {
            clean_allocated_memory(server);
            exit(EXIT_FAILURE);
          }

        } else {
          fprintf(stderr, "Errore: l'opzione --matrici richiede un argomento\n");
          clean_allocated_memory(server);
          exit(EXIT_FAILURE);
        }
        break;
      case 'd':
        if (optarg) {
          printf("Durata: %s\n", optarg);
          if ((server->limit_time = atoi(optarg)) == 0) {
            fprintf(stderr, "Errore: l'opzione --durata richiede un argomento valido\n");
            clean_allocated_memory(server);
            exit(EXIT_FAILURE);
          }
        } else {
          fprintf(stderr, "Errore: l'opzione --durata richiede un argomento\n");
          clean_allocated_memory(server);
          exit(EXIT_FAILURE);
        }
        break;
      case 's':
        seed_flag = false;
        if (optarg) {
          printf("Seed: %s\n", optarg);
          if ((seed = atoi(optarg)) == 0) {
            fprintf(stderr, "Errore: l'opzione --durata richiede un argomento valido\n");
            clean_allocated_memory(server);
            exit(EXIT_FAILURE);
          }
          srand(seed);
        } else {
          fprintf(stderr, "Errore: l'opzione --seed richiede un argomento\n");
          clean_allocated_memory(server);
          exit(EXIT_FAILURE);
        }
        break;
      case 'z':
        dictionary_flag = false;
        if (optarg) {
          printf("Diz: %s\n", optarg);
          server->dictionary = from_dictionary_to_trie(optarg);
          if (server->dictionary == NULL) {
            clean_allocated_memory(server);
            exit(EXIT_FAILURE);
          }
        } else {
          fprintf(stderr, "Errore: l'opzione --diz richiede un argomento\n");
          clean_allocated_memory(server);
          exit(EXIT_FAILURE);
        }
        break;
      case 'k':
        if (optarg) {
          printf("Disconnetti: %s\n", optarg);
          if ((server->disconnect_time = atoi(optarg)) == 0) {
            fprintf(stderr, "Errore: l'opzione --disconnetti-dopo richiede un argomento valido\n");
            clean_allocated_memory(server);
            exit(EXIT_FAILURE);
          }
        } else {
          fprintf(stderr, "Errore: l'opzione --disconnetti-dopo richiede un argomento\n");
          clean_allocated_memory(server);
          exit(EXIT_FAILURE);
        }
        break;
      case '?':
        exit(EXIT_FAILURE);
        break;
      default:
        exit(EXIT_FAILURE);
    }
  }

  // Genera una matrice
  if (matrix_flag) {
    generate_matrix(server->matrices);
  }

  // Imposta il seed per rand
  if (seed_flag) {
    srand(time(NULL));
  }

  // Usa il dizionario di default
  if (dictionary_flag) {
    server->dictionary = from_dictionary_to_trie("./txt/dictionary_ita.txt");
    if (server->dictionary == NULL) {
      clean_allocated_memory(server);
      exit(EXIT_FAILURE);
    }
  }

  if (argc < 3 || argc > 13) {
    fprintf(stderr, "Sintassi : %s nome_server porta_server [--matrici data_filename] [--durata durata_gioco_in_minuti] [--seed rnd_seed] [--diz dizionario] [--disconnetti-dopo tempo_in_minuti]\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Imposta i socket del server
  setup_server_socket(server, argv[optind + 1], argv[optind]);
}

// Inizializza il server
void init_server(server_t *server, int argc, char *argv[]) {
  block_signals();

  server->players = NULL;
  server->scores = NULL;
  server->notice_board = NULL;
  server->dictionary = NULL;
  server->log = NULL;

  server->players = init_players();
  if (server->players == NULL) {
    clean_allocated_memory(server);
    exit(EXIT_FAILURE);
  }

  server->scores = init_scores();
  if (server->scores == NULL) {
    clean_allocated_memory(server);
    exit(EXIT_FAILURE);
  }

  server->notice_board = init_notice_board();
  if (server->notice_board == NULL) {
    clean_allocated_memory(server);
    exit(EXIT_FAILURE);
  }

  server->matrices = init_matrices();
  if (server->matrices == NULL) {
    clean_allocated_memory(server);
    exit(EXIT_FAILURE);
  }

  server->log = init_log("csv/logs.csv");
  if (server->log == NULL) {
    clean_allocated_memory(server);
    exit(EXIT_FAILURE);
  }

  server->limit_time = 180;
  server->disconnect_time = 60;
  server->curr_time = 0;

  server->paused = false;
  server->active = true;
  server->newgame_active = false;
  server->scorer_active = false;

  pthread_mutex_init(&server->mutex, NULL);
  pthread_cond_init(&server->cond, NULL);

  server->tid = pthread_self();
  printf("%lu\n", server->tid);

  // Controlla i parametri inseriti
  handle_arguments(argc, argv, server);
}

// Crea il socket per il server
void setup_server_socket(server_t *server, const char *port, const char *ip) {
  struct sockaddr_in server_addr;
  int server_port = atoi(port);
  if (server_port == 0 && strcmp(port, "0") != 0) {
    fprintf(stderr, "%s non è una porta ammissibile\n", port);
    exit(EXIT_FAILURE);
  }

  server->fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server->fd < 0) {
    perror("Errore creazione socket");
    exit(EXIT_FAILURE);
  }

  int opt = 1;
  // Imposta il riuso della porta
  if (setsockopt(server->fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
    perror("setsockopt");
    close(server->fd);
    exit(EXIT_FAILURE);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(server_port);
  if (strcmp(ip, "localhost") == 0) {
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  } else {
    server_addr.sin_addr.s_addr = inet_addr(ip);
  }

  if (bind(server->fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Errore bind");
    exit(EXIT_FAILURE);
  }

  if (listen(server->fd, 10) < 0) {
    perror("Errore listen");
    exit(EXIT_FAILURE);
  }
}

// Invia la risposta al client, dopo aver ricevuto il comando di registrazione dal client
void command_registration(client_t *client, server_t *server) {
  char msg[MSG_SIZE];

  if (search_player(server->players, client->from_client.data) == NULL) {
    // Crea il giocatore
    client->player = add_player(server->players, client->from_client.data);
    client->connected = true;

    // Imposta e manda il messaggio
    sprintf(msg, "Il nome che hai fornito è stato registrato.\n%c", MSG_REGISTRA_UTENTE);
    client->to_client = fill_data(msg, strlen(msg), MSG_OK);
    send_data(client->fd, &client->to_client);

    // Manda il tempo per la disconnessione
    send_time(client->fd, &server->disconnect_time);
    printf("disconnect_time %d\n", server->disconnect_time);

    // Scrive nel file di log
    write_log(server->log, client->player->name, "REGISTRAZIONE", "Utente registrato");

  } else {
    // Imposta e manda il messaggio
    sprintf(msg, "Il nome che hai fornito esiste già, prova con un altro nome usando lo stesso comando.\n%c", MSG_REGISTRA_UTENTE);
    client->to_client = fill_data(msg, strlen(msg), MSG_ERR);
    send_data(client->fd, &client->to_client);
    client->player = NULL;
  }
}

// Riceve la parola dal client la elabora e poi manda la risposta al client
void command_word(client_t *client, server_t *server) {
  char *word = client->from_client.data;
  char msg[DATA_SIZE];

  // Se pausa risponde con un messaggio di errore
  if (server->paused) {
    sprintf(msg, "Il gioco è in pausa, mancano ancora %u secondi alla nuova partita.\n%c", PAUSE_TIME - server->curr_time, MSG_PAROLA);
    client->to_client = fill_data(msg, strlen(msg), MSG_ERR);
    send_data(client->fd, &client->to_client);
    return;
  }

  unsigned int score = 0;
  bool vtw = validate_trie_word(server->dictionary, word);
  bool vmw = validate_matrix_word(server->matrices->head->data, word, &score);

  if (vtw && vmw) {
    // Imposta e invia il messaggio per la correttezza della parola
    if (search_word(client->player->words, word)) {
      sprintf(msg, "La parola %s è corretta, ma ripetuta, il punteggio della parola è 0.\n", word);
    } else {
      sprintf(msg, "La parola %s è corretta, il punteggio della parola è %u.\n", word, score);
      insert_word(client->player->words, word);
      client->player->score += score;
      printf("client score : %d\n", client->player->score);
    }
    client->to_client = fill_data(msg, strlen(msg), MSG_PUNTI_PAROLA);
    send_data(client->fd, &client->to_client);
  } else {
    // Imposta e invia il messaggio di errore
    sprintf(msg, "La parola %s non è corretta.\n%c", word, MSG_PAROLA);
    client->to_client = fill_data(msg, strlen(msg), MSG_ERR);
    send_data(client->fd, &client->to_client);
  }
  write_log(server->log, client->player->name, "PAROLA", msg);
}

// Cancella il giocatore dai giocatori
void command_delete(client_t *client, server_t *server) {
  char msg[MSG_SIZE];

  write_log(server->log, client->player->name, "CANCELLAZIONE", "Utente cancellato");
  pthread_exit(NULL);
}

// Invia la matrice al client
void command_matrix(client_t *client, server_t *server) {
  printf("%d\n", server->curr_time);
  char msg[MSG_SIZE];

  if (server->paused) {
    // Imposta e invia il messaggio al client
    sprintf(msg, "\nIl gioco è in pausa, ricomincerà fra %u secondi\n", PAUSE_TIME - server->curr_time);
    client->to_client = fill_data(msg, strlen(msg), MSG_TEMPO_ATTESA);
    send_data(client->fd, &client->to_client);
  } else {
    // Imposta la matrice e il messaggio del tempo mancante alla pausa
    char msg_matrix[MSG_SIZE];

    sprint_matrix(server->matrices->head->data, msg_matrix);
    sprintf(msg, "\nIl gioco è in corso, andrà in pausa fra %u secondi\n", server->limit_time - server->curr_time);
    strcat(msg_matrix, msg);

    // Invia il messaggio al client
    client->to_client = fill_data(msg_matrix, strlen(msg_matrix), MSG_MATRICE);
    send_data(client->fd, &client->to_client);
  }
}

// Il client associato con il nome si ricollega
void command_login(client_t *client, server_t *server) {
  if (client == NULL || server == NULL || server->players == NULL) {
    fprintf(stderr, "Parametro nullo passato a command_login\n");
    return;
  }

  client->player = search_player(server->players, client->from_client.data);
  if (client->player != NULL) {
    client->player->connected = true;
  }
}

// Invia messaggio sulla bacheca
void command_post_msg(client_t *client, server_t *server) {
  printf("message : %s\n", client->from_client.data);
  message_t message;
  char msg[MSG_SIZE];

  // Inserisce il messaggio nella bacheca
  if (!insert_message(server->notice_board, client->player->name, client->from_client.data)) {
    remove_message(server->notice_board, &message);
    printf("message removed : %s %s\n", message.name, message.text);
    if (!insert_message(server->notice_board, client->player->name, client->from_client.data)) {
      // Imposta e invia il messaggio di errore al client
      sprintf(msg, "Non è stato possibile inserire la parola nella bacheca\n%c", MSG_POST_BACHECA);
      client->to_client = fill_data(msg, strlen(msg), MSG_ERR);
      send_data(client->fd, &client->to_client);
      return;
    }
  }
  // Imposta e invia il messaggio di successo al client
  sprintf(msg, "La parola è stata inserita nella bacheca\n%c", MSG_POST_BACHECA);
  client->to_client = fill_data(msg, strlen(msg), MSG_OK);
  send_data(client->fd, &client->to_client);
}

// Mostra la bacheca dei messaggi
void command_show_msg(client_t *client, server_t *server) {
  print_messages(server->notice_board, "csv/notice_board.csv");
  client->to_client = fill_data("", 0, MSG_SHOW_BACHECA);
  send_data(client->fd, &client->to_client);
}

// Thread che gestisce il tempo del gioco
void *timer_thread(void *arg) {
  server_t *server = (server_t *)arg;

  while (1) {
    server->curr_time = 0;
    server->paused = false;
    while (server->curr_time < server->limit_time) {
      if (!server->active) {
        printf("timer_thread terminato\n");
        return NULL;
      }
      server->curr_time++;
      sleep(1);
      // printf("Timer : %d secondi\n", server->curr_time);
      fflush(stdout);
    }
    printf("INIZIO DELLA PAUSA\n");
    server->curr_time = 0;
    server->paused = true;
    pthread_cond_broadcast(&server->cond);
    while (server->curr_time < PAUSE_TIME) {
      if (!server->active) {
        printf("timer_thread terminato\n");
        return NULL;
      }
      server->curr_time++;
      sleep(1);
      // printf("Pausa : %d secondi\n", server->curr_time);
      fflush(stdout);
    }
    printf("FINE DELLA PAUSA\n");
  }
}

// Thread che gestisce il nuovo gioco
void *newgame_thread(void *arg) {
  server_t *server = (server_t *)arg;

  pthread_mutex_lock(&server->mutex);

  while (server->active) {
    while (!server->newgame_active && server->active) {
      pthread_cond_wait(&server->cond, &server->mutex);
    }
    if (!server->active) {
      printf("newgame_thread fine\n");
      break;
    }

    printf("HO GENERATO UN NUOVO GIOCO\n");
    reset_players(server->players);
    generate_matrix(server->matrices);

    server->newgame_active = false;
  }

  pthread_mutex_unlock(&server->mutex);

  return NULL;
}

// Thread che gestisce l'elaborazione della classifica
void *scorer_thread(void *arg) {
  server_t *server = (server_t *)arg;

  pthread_mutex_lock(&server->mutex);
  while (server->active) {
    // Attende che i score_sender_thread abbiano finito di inviare i punteggi
    while (!server->scorer_active && server->active) {
      pthread_cond_wait(&server->cond, &server->mutex);
    }
    if (!server->active) {
      printf("scorer_thread fine\n");
      break;
    }

    printf("Elaborazione dei punteggi completata.\n");

    FILE *file = fopen(PATH_SCORER_CSV, "w");
    score_t score;
    while (remove_score(server->scores, &score)) {
      fprintf(file, "%s,%u\n", score.name, score.point);
    }
    fclose(file);

    server->scorer_active = false;
    // Sveglia tutti i score_sender_thread
    pthread_cond_broadcast(&server->cond);
  }
  pthread_mutex_unlock(&server->mutex);
  return NULL;
}

// Thread che gestisce l'invio della classifica al client
void *score_sender_thread(void *arg) {
  client_thread_arg_t *t = (client_thread_arg_t *)arg;

  if (t == NULL) {
    fprintf(stderr, "Parametro non valido passato a score_sender_thread\n");
    return NULL;
  }

  client_t *client = t->client;
  server_t *server = t->server;

  if (client == NULL || server == NULL) {
    fprintf(stderr, "Parametro non valido passato a score_sender_thread\n");
    return NULL;
  }

  client->sender_active = true;
  static int score_sender_number = 0;
  static int send = 0;

  pthread_mutex_lock(&server->mutex);

  score_sender_number++;
  while (server->active) {
    while (!server->paused && !client->terminate_sender) {
      pthread_cond_wait(&server->cond, &server->mutex);
    }

    if (client->terminate_sender) {
      score_sender_number--;
      break;
    }

    printf("Invio dei punteggi ai clienti.\n");

    if (server == NULL || server->scores == NULL || client == NULL || client->player == NULL) {
      fprintf(stderr, "Errore: puntatore nullo rilevato.\n");
      fflush(stderr);
      break;
    }

    if (client->player->name == NULL) {
      fprintf(stderr, "Errore: il nome del giocatore è nullo.\n");
      fflush(stderr);
      break;
    }

    if (strlen(client->player->name) == 0) {
      fprintf(stderr, "Errore: il nome del giocatore è vuoto.\n");
      fflush(stderr);
      break;
    }

    insert_score(server->scores, client->player->score, client->player->name);

    send++;

    server->scorer_active = true;
    // Attiva scorer_thread e newgame_thread non appena tutti i client hanno inserito il punteggio nella coda
    if (send == score_sender_number) {
      server->newgame_active = true;
      pthread_cond_broadcast(&server->cond);
      send = 0;
    }

    // Attende che lo scorer_thread finisca
    while (server->scorer_active) {
      pthread_cond_wait(&server->cond, &server->mutex);
    }
    char msg[] = "CIAO";
    client->to_client = fill_data(msg, strlen(msg), MSG_PUNTI_FINALI);
    send_data(client->fd, &client->to_client);
    break;
  }
  client->sender_active = false;
  pthread_mutex_unlock(&server->mutex);
  return NULL;
}

void cleanup_client(void *arg) {
  client_thread_arg_t *t = (client_thread_arg_t *)arg;

  if (t == NULL) {
    fprintf(stderr, "Argomenti non validi passati a cleanup_client\n");
    return;
  }

  clients_t *clients = t->clients;
  client_t *client = t->client;
  server_t *server = t->server;

  if (clients == NULL || client == NULL || server == NULL) {
    fprintf(stderr, "Argomenti non validi passati a cleanup_client\n");
    return;
  }

  pthread_mutex_lock(&clients->mutex);

  printf("Cleanup: %d\n", client->fd);

  client->terminate_sender = true;

  pthread_cond_broadcast(&server->cond);

  if (client->fd > -1) {
    close(client->fd);
    client->fd = -1;
  }

  if (server->active && client->player && client->connected) {
    if (client->player->name[0] != '\0') {
      printf("%s\n", client->player->name);
      delete_player(server->players, client->player->name);
    }
  }

  // Riduce il numero di client online

  clients->num_online--;

  free(t);

  pthread_mutex_unlock(&clients->mutex);
}

void signal_handler(int signum) {
}

// Thread che gestisce il client
void *client_thread(void *arg) {
  client_thread_arg_t *t = (client_thread_arg_t *)arg;

  clients_t *clients = t->clients;
  client_t *client = t->client;
  server_t *server = t->server;

  pthread_cleanup_push(cleanup_client, t);

  while (1) {
    if (!client->sender_active && !server->paused) {
      pthread_t tid;
      pthread_create(&tid, NULL, score_sender_thread, t);
      pthread_detach(tid);
    }

    // Leggo il comando dal client
    int retval = receive_data(client->fd, &client->from_client);

    if (retval == EBADF) {
      printf("CLIENT PULITO A CAUSA DELLA CHIUSURA DEL SERVER\n");
      break;
    } else if (retval == EINTR) {
      printf("CLIENT PULITO CON LA CHIUSURA DEL SERVER\n");
      break;
    } else if (retval <= 0) {
      printf("CLIENT PULITO PER INTERRUZIONE DEL CLIENT\n");
      break;
    }

    switch (client->from_client.type) {
      case MSG_REGISTRA_UTENTE:
        command_registration(client, server);
        break;
      case MSG_PAROLA:
        command_word(client, server);
        break;
      case MSG_MATRICE:
        command_matrix(client, server);
        break;
      case MSG_CANCELLA_UTENTE:
        command_delete(client, server);
        break;
      case MSG_LOGIN_UTENTE:
        command_login(client, server);
        break;
      case MSG_POST_BACHECA:
        command_post_msg(client, server);
        break;
      case MSG_SHOW_BACHECA:
        command_show_msg(client, server);
        break;
      case MSG_DISCONNECT:
        client->connected = false;
        pthread_exit(NULL);
        break;
      default:
        break;
    }
    fprintf(stdout, "Cliente : %d collegato\n", client->fd);
    fflush(stdout);
  }

  fprintf(stdout, "Cliente : %d scollegato\n", client->fd);
  fflush(stdout);

  pthread_cleanup_pop(1);

  return NULL;
}

// Inizializza i client
void init_clients(clients_t *clients) {
  clients->num_online = 0;
  pthread_mutex_init(&clients->mutex, NULL);
  for (int i = 0; i < MAX_CLIENTS; i++) {
    clients->client[i].fd = -1;
    clients->client[i].player = NULL;
    clients->client[i].sender_active = false;
    clients->client[i].terminate_sender = false;
    clients->client[i].connected = false;
    memset(&clients->client[i].from_client, 0, sizeof(data_t));
    memset(&clients->client[i].to_client, 0, sizeof(data_t));
  }
}

// Crea il thread del client
int create_client_thread(clients_t *clients, server_t *server, int fd) {
  pthread_mutex_lock(&clients->mutex);

  if (clients->num_online >= MAX_CLIENTS) {
    close(fd);
    pthread_mutex_unlock(&clients->mutex);
    fprintf(stderr, "Raggiunto il massimo numero di clienti connessi\n");
    return -1;
  }

  for (int i = 0; i < MAX_CLIENTS; i++) {
    // Trova un slot libero
    if (clients->client[i].fd == -1) {
      clients->client[i].fd = fd;

      client_thread_arg_t *args = malloc(sizeof(client_thread_arg_t));
      if (args == NULL) {
        perror("Fallita la allocazione della memoria per client_thread_t");
        close(fd);
        clients->client[i].fd = -1;
        pthread_mutex_unlock(&clients->mutex);
        return -1;
      }
      args->clients = clients;
      args->client = &clients->client[i];
      args->server = server;

      if (pthread_create(&clients->client[i].tid, NULL, client_thread, args) != 0) {
        perror("Fallita la creazione di un nuovo thread per il nuovo cliente");
        close(fd);
        free(args);
        clients->client[i].fd = -1;
        pthread_mutex_unlock(&clients->mutex);
        return -1;
      }
      pthread_detach(clients->client[i].tid);
      clients->num_online++;
      pthread_mutex_unlock(&clients->mutex);
      return 1;
    }
  }
  close(fd);
  pthread_mutex_unlock(&clients->mutex);
  return -1;
}

int main(int argc, char *argv[]) {
  server_t server;
  init_server(&server, argc, argv);

  pthread_t newgame_tid, timer_tid, signal_tid, scorer_tid;

  SYSCT(pthread_create(&newgame_tid, NULL, newgame_thread, &server), "pthread_create timer_thread")
  pthread_detach(newgame_tid);

  SYSCT(pthread_create(&timer_tid, NULL, timer_thread, &server), "pthread_create timer_thread")
  pthread_detach(timer_tid);

  SYSCT(pthread_create(&scorer_tid, NULL, scorer_thread, &server), "pthread_create signal_handler_thread")
  pthread_detach(scorer_tid);

  clients_t clients;
  init_clients(&clients);
  int client_fd;

  client_thread_arg_t arg;
  arg.clients = &clients;
  arg.server = &server;

  SYSCT(pthread_create(&signal_tid, NULL, signal_handler_thread, &arg), "pthread_create signal_handler_thread")
  pthread_detach(signal_tid);

  while (1) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    client_fd = accept(server.fd, (struct sockaddr *)&client_addr, &client_addr_len);

    if (client_fd < 0) {
      if (!server.active) {
        sleep(2);
        printf("Il server è stato chiuso\n");
        break;
      }
      printf("errno : %d", errno);
      perror("accept");
      continue;
    }

    if (create_client_thread(&clients, &server, client_fd) != -1) {
      printf("Client %d creato", client_fd);
    }
  }
  exit(EXIT_SUCCESS);
}

// Blocca i segnali su ogni thread
void block_signals(void) {
  sigset_t set;

  sigfillset(&set);
  // sigdelset(&set, SIGQUIT);
  sigdelset(&set, SIGUSR1);

  SYSC(pthread_sigmask(SIG_BLOCK, &set, NULL), "pthread_sigmask");

  struct sigaction sa;
  sa.sa_handler = signal_handler;
  sa.sa_flags = 0;
  sigemptyset(&sa.sa_mask);
  SYSC(sigaction(SIGUSR1, &sa, NULL), "sigaction");
}

// Thread che gestisce determinati segnali
void *signal_handler_thread(void *arg) {
  client_thread_arg_t *t = (client_thread_arg_t *)arg;
  server_t *server = t->server;
  clients_t *clients = t->clients;

  sigset_t set;
  int sig;
  sigemptyset(&set);
  sigaddset(&set, SIGINT);

  while (server->active) {
    if (sigwait(&set, &sig) != 0) {
      perror("sigwait failed");
      continue;
    }

    if (sig == SIGINT) {
      pthread_mutex_lock(&server->mutex);

      printf("\nPulizia delle risorse\n");
      server->active = false;
      pthread_cond_broadcast(&server->cond);

      for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients->client[i].fd >= 0) {
          pthread_kill(clients->client[i].tid, SIGUSR1);
          close(clients->client[i].fd);
        }
      }

      sleep(2);
      clean_allocated_memory(server);

      if (server->fd > -1) {
        pthread_kill(server->tid, SIGUSR1);
        close(server->fd);
        server->fd = -1;
      }

      pthread_mutex_unlock(&server->mutex);
    }
  }
  return NULL;
}
