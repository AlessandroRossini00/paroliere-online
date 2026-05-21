#!/bin/bash

ID=$1

# Indirizzo IP del server
HOST="localhost"
PORT="2222"
EXEC="./bin/paroliere_cl"

# Array per parole
MAX_P=(7)
ARRAY_P=("p cantiere" "p casa" "p quanti" "p rema" "p re" "p canti" "p nere")

# Array per messaggi
MAX_MSG=(4)
ARRAY_MSG=("msg ciao, sono client$ID" "msg come sta andando oggi?" "msg Sto vincendo!" "msg Non avete speranza contro di me!!!!")

MAX_RANDOM=(10)
# Esegui il client e invia i comandi
{   
    echo "registra_utente client$ID"
    sleep $((RANDOM % $MAX_RANDOM))

    echo ${ARRAY_P[RANDOM % ($MAX_P - 1)]}
    sleep $((RANDOM % $MAX_RANDOM))

    echo "p parola1"
    sleep $((RANDOM % $MAX_RANDOM))

    echo "msg messaggio dalla client$ID"
    sleep $((RANDOM % $MAX_RANDOM))

    echo ${ARRAY_P[RANDOM % ($MAX_P - 1)]}
    sleep $((RANDOM % $MAX_RANDOM))

    echo ${ARRAY_MSG[RANDOM % ($MAX_MSG - 1)]}
    sleep $((RANDOM % $MAX_RANDOM))

    echo "show-msg"
    sleep $((RANDOM % $MAX_RANDOM))

    echo "matrice"
    sleep $((RANDOM % $MAX_RANDOM))

    echo ${ARRAY_P[RANDOM % ($MAX_P - 1)]}
    sleep $((RANDOM % $MAX_RANDOM))

    echo "matrice"
    sleep $((RANDOM % $MAX_RANDOM))

    echo "cancella_utente"
    sleep $((RANDOM % $MAX_RANDOM))

    echo "registra_utente amarena$ID"
    sleep $((RANDOM % $MAX_RANDOM))
    echo "fine"
} | $EXEC $HOST $PORT