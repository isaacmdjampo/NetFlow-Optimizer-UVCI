CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
SRC = src/main.c src/graphe.c src/liste_chainee.c src/dijkstra.c src/backtracking.c src/securite.c src/utils.c
OBJ = $(SRC:.c=.o)
all: netflow
netflow: $(OBJ)
$(CC) $(CFLAGS) -o netflow $(OBJ)
%.o: %.c
$(CC) $(CFLAGS) -c $< -o $@
clean:
rm -f netflow $(OBJ)
run: netflow
./netflow
test: netflow
@echo "Tests à implémenter"
.PHONY: all clean run test
