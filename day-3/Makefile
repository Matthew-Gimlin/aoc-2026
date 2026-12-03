CC = cc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -O2
SRCS = main.c
EXEC = main

.PHONY: all clean

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(EXEC)

clean:
	rm -f $(EXEC)
