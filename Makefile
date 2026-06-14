CC     = gcc
CFLAGS = -Wall -I include

SRC = src/main.c src/lista.c src/pilha.c src/fila.c

all:
	$(CC) $(CFLAGS) -o Music_Player $(SRC)

clean:
	rm -f Music_Player
