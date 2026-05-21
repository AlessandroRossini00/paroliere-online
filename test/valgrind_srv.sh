#!/bin/bash
clear
make

# Percorso dell'eseguibile del server
SERVER="./bin/paroliere_srv"

# Parametri del server
SERVER_ARGS="localhost 2222"
SERVER_ARGS1="localhost 2222 --matrici txt/matrix.txt --durata 1 --seed 50 --diz txt/dictionary_ita.txt --disconnetti-dopo 1"

# Comando Valgrind
VALGRIND="valgrind --tool=memcheck --leak-check=full --track-origins=yes --verbose"

# Avvia il server con Valgrind
$VALGRIND $SERVER $SERVER_ARGS
