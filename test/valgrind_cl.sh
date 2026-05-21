#!/bin/bash
clear
make

CLIENT="./bin/paroliere_cl"
HOST="localhost"
PORT="2222"
VALGRIND="valgrind --tool=memcheck --leak-check=full --track-origins=yes --verbose"

$VALGRIND $CLIENT $HOST $PORT

#debbug race condition e deadlock in ambiente multithread
#--tool=drd -v --log-file=drd.log
#--tool=helgrind -v --log-file=hg.log