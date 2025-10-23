CC = gcc
CFLAGS = -std=c11 -Wall -Wextra

all: score tempconv

score: score.c
	$(CC) $(CFLAGS) -o score score.c

tempconv: tempconv.c
	$(CC) $(CFLAGS) -o tempconv tempconv.c

clean:
	rm -f score tempconv
