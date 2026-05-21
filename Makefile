CC = gcc
CFLAGS = -Wall -g -pedantic -pthread
LIBS = -lpthread

# Path files
PATH_EXE = bin/
PATH_OBJ = obj/
PATH_SRC = src/
PATH_HDR = hdr/
PATH_UTILS = utils/

# Header files
HDR_MACROS = $(PATH_HDR)macros.h
HDR_GLOBAL = $(PATH_HDR)global.h
HDR_MATRIX = $(PATH_HDR)matrix.h
HDR_DICTIONARY = $(PATH_HDR)dictionary.h
HDR_CLIENT = $(PATH_HDR)client.h
HDR_SERVER = $(PATH_HDR)server.h
HDR_PLAYERS = $(PATH_HDR)players.h
HDR_WORDS = $(PATH_HDR)words.h
HDR_SCORER  = $(PATH_HDR)scorer.h
HDR_NOTICE = $(PATH_HDR)notice-board.h

# Name files
NAME1 = paroliere_srv
NAME2 = paroliere_cl
NAME3 = global
NAME4 = matrix
NAME5 = dictionary
NAME6 = players
NAME7 = words
NAME8 = scorer
NAME9 = notice-board


# Executable files
EXE1 = $(PATH_EXE)$(NAME1)
EXE2 = $(PATH_EXE)$(NAME2)

# Object files
OBJ1 = $(PATH_OBJ)$(NAME1).o
OBJ2 = $(PATH_OBJ)$(NAME2).o
OBJ3 = $(PATH_OBJ)$(NAME3).o
OBJ4 = $(PATH_OBJ)$(NAME4).o
OBJ5 = $(PATH_OBJ)$(NAME5).o
OBJ6 = $(PATH_OBJ)$(NAME6).o
OBJ7 = $(PATH_OBJ)$(NAME7).o
OBJ8 = $(PATH_OBJ)$(NAME8).o
OBJ9 = $(PATH_OBJ)$(NAME9).o


# Source files
SRC1 = $(PATH_SRC)$(NAME1).c
SRC2 = $(PATH_SRC)$(NAME2).c

# Utils files
UTILS1 = $(PATH_UTILS)$(NAME3).c
UTILS2 = $(PATH_UTILS)$(NAME4).c
UTILS3 = $(PATH_UTILS)$(NAME5).c
UTILS4 = $(PATH_UTILS)$(NAME6).c
UTILS5 = $(PATH_UTILS)$(NAME7).c
UTILS6 = $(PATH_UTILS)$(NAME8).c
UTILS7 = $(PATH_UTILS)$(NAME9).c



# Targets
all: clean $(EXE1) $(EXE2) 

# Creo file eseguibile nella cartella bin
# paroliere_srv
$(EXE1): $(OBJ1) $(OBJ3) $(OBJ4) $(OBJ5) $(OBJ6) $(OBJ7) $(OBJ8) $(OBJ9)
	$(CC) $(CFLAGS) -o $(EXE1) $(OBJ1) $(OBJ3) $(OBJ4) $(OBJ5) $(OBJ6) $(OBJ7) $(OBJ8) $(OBJ9)
# paroliere_cl
$(EXE2): $(OBJ2) $(OBJ3) $(OBJ4) $(OBJ5) 
	$(CC) $(CFLAGS) -o $(EXE2) $(OBJ2) $(OBJ3) $(OBJ4) $(OBJ5)

# Creo file oggetto nella cartella obj
# paroliere_srv
$(OBJ1): $(SRC1) $(HDR_MACROS) $(HDR_DICTIONARY) $(HDR_MATRIX) $(HDR_SERVER) $(HDR_GLOBAL) $(HDR_PLAYERS) $(HDR_WORDS) $(HDR_SCORER) $(HDR_NOTICE)
	$(CC) $(CFLAGS) -c $(SRC1) -o $(OBJ1)
# paroliere_cl #matrix devo togliere
$(OBJ2): $(SRC2) $(HDR_MACROS) $(HDR_MATRIX) $(HDR_CLIENT) $(HDR_GLOBAL)
	$(CC) $(CFLAGS) -c $(SRC2) -o $(OBJ2)
# global
$(OBJ3): $(UTILS1) $(HDR_MACROS) $(HDR_GLOBAL)
	$(CC) $(CFLAGS) -c $(UTILS1) -o $(OBJ3)
# matrix
$(OBJ4): $(UTILS2) $(HDR_MACROS) $(HDR_GLOBAL) $(HDR_MATRIX)
	$(CC) $(CFLAGS) -c $(UTILS2) -o $(OBJ4)
# dictionary
$(OBJ5): $(UTILS3) $(HDR_MACROS) $(HDR_GLOBAL) $(HDR_DICTIONARY)
	$(CC) $(CFLAGS) -c $(UTILS3) -o $(OBJ5)
# players
$(OBJ6): $(UTILS4) $(HDR_MACROS) $(HDR_GLOBAL) $(HDR_PLAYERS) $(HDR_WORDS)
	$(CC) $(CFLAGS) -c $(UTILS4) -o $(OBJ6)
# words
$(OBJ7): $(UTILS5) $(HDR_MACROS) $(HDR_GLOBAL) $(HDR_WORDS)
	$(CC) $(CFLAGS) -c $(UTILS5) -o $(OBJ7)

$(OBJ8): $(UTILS6) $(HDR_MACROS) $(HDR_GLOBAL) $(HDR_SCORER)
	$(CC) $(CFLAGS) -c $(UTILS6) -o $(OBJ8)

$(OBJ9): $(UTILS7) $(HDR_MACROS) $(HDR_GLOBAL) $(HDR_NOTICE)
	$(CC) $(CFLAGS) -c $(UTILS7) -o $(OBJ9)
# Muove i file eseguibili dalla cartella bin nella cartella radice
move_out:
	mv $(PATH_EXE)/* ./

# Muove i file eseguibili dalla cartella radice nella cartella bin
move_in: 
	mv $(NAME1) $(NAME2) $(PATH_EXE)

# Pulisce le cartelle obj e bin
clean:
	rm -f $(PATH_OBJ)/*.o $(PATH_EXE)/* 
