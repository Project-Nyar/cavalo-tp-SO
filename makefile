CC = gcc
CFLAGS = -Wall -pthread

all:
	$(CC) $(CFLAGS) main.c -o corrida

run:
	./corrida

clean:
	rm -f corrida