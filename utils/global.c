#include "../hdr/global.h"

// Imposta i dati da inviare
data_t fill_data(const char *data, int length, char type) {
  data_t d;
  memset(&d, 0, sizeof(d));
  strncpy(d.data, data, DATA_SIZE - 1);
  d.length = length < DATA_SIZE ? length : DATA_SIZE - 1;
  d.type = type;
  return d;
}

// Riceve i dati
int receive_data(int fd, data_t *data) {
  ssize_t num_read;
  // Leggi il tipo di dato
  num_read = read(fd, data, sizeof(data->type) + sizeof(data->length));
  if (num_read < 0) {
    if (errno == EBADF) {
      return EBADF;
    }
    if (errno == EINTR) {
      return EINTR;
    }
    close(fd);
    return num_read;
  } else if (num_read == 0) {
    close(fd);
    return num_read;
  }

  // Leggi i dati effettivi
  if (data->length > 0) {
    num_read = read(fd, data->data, data->length);
    if (num_read < 0) {
      if (errno == EINTR) {
        return EINTR;
      }
      if (errno == EBADF) {
        return EBADF;
      }
      close(fd);
      return num_read;
    } else if (num_read == 0) {
      close(fd);
      return num_read;
    }
    data->data[data->length] = '\0';
  }

  return 1;
}

// Invio dei dati
int send_data(int fd, const data_t *data) {
  ssize_t sent;

  // Invio del tipo di messaggio
  sent = write(fd, data, sizeof(data->type) + sizeof(data->length));
  if (sent < 0) {
    close(fd);
    return sent;
  } else if (sent == 0) {
    close(fd);
    return sent;
  }

  // Invio dei dati effettivi
  if (data->length > 0) {
    sent = write(fd, data->data, data->length);
    if (sent < 0) {
      close(fd);
      return sent;
    } else if (sent == 0) {
      close(fd);
      return sent;
    }
  }

  return 1;
}

// Riceve il tempo
void receive_time(int fd, unsigned int *time) {
  ssize_t num_read;
  // Leggi il tempo
  num_read = read(fd, time, sizeof(*time));
  if (num_read < 0) {
    pthread_exit(NULL);
  } else if (num_read == 0) {
    pthread_exit(NULL);
  }
}

// Invia il tempo
void send_time(int fd, unsigned int *time) {
  ssize_t sent;

  sent = write(fd, time, sizeof(*time));
  if (sent < 0) {
    pthread_exit(NULL);
  } else if (sent == 0) {
    pthread_exit(NULL);
  }
}
