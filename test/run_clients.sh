#!/bin/bash
clear
make

# Intervallo per generare i client
FROM=$1
TO=$2
# Numero di client da simulare
MAX_SCRIPTS=3
for ((i=FROM; i<=TO; i++))
do
    # Genera un numero casuale tra 1 e MAX_SCRIPTS
    n=$((RANDOM % MAX_SCRIPTS + 1))  
    ./test/run_client$n.sh $i &
done

# Attendi il completamento di tutti i processi in background
wait
echo "Tutti i client hanno terminato le loro sessioni."