CC = gcc
CFLAGS = -std=c17 -pedantic -Wall -Wextra -D_DEFAULT_SOURCE

all: zombie controller labo

zombie: zombie.c utils.c utils.h
	$(CC) $(CFLAGS) zombie.c utils.c -o zombie

controller: controller.c utils.c utils.h
	$(CC) $(CFLAGS) controller.c utils.c -o controller

labo: labo.c utils.c utils.h
	$(CC) $(CFLAGS) labo.c utils.c -o labo

clean:
	rm -f zombie controller labo