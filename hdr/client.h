#ifndef CLIENT_H
#define CLIENT_H

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include "../hdr/global.h"
#include "../hdr/macros.h"

typedef struct client {
  int fd;
  unsigned int disconnect_time;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
  bool connected;
  bool registered;
  bool prompted;
  bool point_active;
  bool points_ready;
  bool end;
  char name[100];
  struct sockaddr_in *addr;
  pthread_t receive_tid;
  pthread_t tid;
  data_t from_server;
  data_t to_server;
} client_t;

void disconnect_client(client_t *client);
// Prompt del client per usare diversi comandi
void client_prompt(client_t *client, struct sockaddr_in *addr);
// Configura il gestore del segnale
void setup_alarm(void (*handler)(int));
// Disconnette il client dal server per inattività
void handle_alarm(int sig);
// Configura indirizzo
void setup_address(const char *port, const char *hostname, struct sockaddr_in *addr);
// Configura host
bool setup_host(const char *hostname, struct in_addr *addr);
// Connette il client al server
bool connect_client(client_t *client, struct sockaddr_in *addr);
// Esegue un determinato comando se esiste
void handle_command(const char *command, char *param, char *other, client_t *client, struct sockaddr_in *addr);
// Fa controlli, avvia il comando login_utente se non è presente nessun errore
void handle_login(const char *command, char *param, client_t *client, struct sockaddr_in *addr);
// Avvia il comando login_utente
void command_login(client_t *client, struct sockaddr_in *addr);
// Avvia il comando fine
void command_end(client_t *client, struct sockaddr_in *addr);
// Avvia il comando aiuto
void command_help(void);
// Fa controlli, avvia il comando cancella_utente se non è presente nessun errore
void handle_delete(client_t *client);
// Avvia il comando cancella_utente
void command_delete(client_t *client);
// Fa controlli, avvia il comando matrice se non è presente nessun errore
void handle_matrix(client_t *client);
// Avvia il comando matrice
void command_matrix(client_t *client);
// Fa controlli, avvia il comando p se non è presente nessun errore
void handle_word(const char *param, const char *other, client_t *client);
// Avvia il comando p
void command_word(client_t *client, const char *word);
// Fa controlli, avvia il comando registra_utente se non è presente nessun errore
void handle_registration(char *param, char *other, client_t *client, struct sockaddr_in *addr);
// Avvia il comando registra_utente
void command_registration(client_t *client, struct sockaddr_in *addr);
// Avvia la prompt per registrare un nome valido
void prompt_registration(char *param, client_t *client);
// Controlla input per la registrazione
bool validate_input(char *input);

#endif
