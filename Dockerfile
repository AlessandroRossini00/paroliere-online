# Usa l'immagine ufficiale di Ubuntu come immagine di base
FROM ubuntu:latest

# Aggiorna l'indice dei pacchetti e installa 'make'
RUN apt-get update && apt-get install -y \
    make \
    gcc \
    gdb \
    valgrind

# Copia tutti i file della directory corrente nel container, escluso il Dockerfile
COPY . /usr/src/my_app

# Imposta la directory di lavoro
WORKDIR /usr/src/my_app

# docker exec -it <container_id> /bin/bash
# esegue un nuovo comando in un container esistente.
# -it: Esegue il container in modalità interattiva e attiva un terminale.
# /bin/bash: Questo è il comando da eseguire all’interno del container. 
# In questo caso, si tratta di avviare la shell bash.

# docker cp . <container_id>:/usr/src/my_app
# copia la cartella locale . nella cartella /usr/src/my_app del container

# docker build -t image .
# -t nome_immagine:tag specifica il nome e il tag dell’immagine. 
# Se non si specifica un tag, Docker userà latest come tag predefinito.
# . indica la directory corrente, che dovrebbe contenere il Dockerfile.

# docker run --rm -it image
# crea e avvia un nuovo container.
# --rm: Rimuove automaticamente il container al termine dell’esecuzione.
# -it: Esegue il container in modalità interattiva e attiva un terminale.
