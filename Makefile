CC = gcc
CFLAGS = -std=c99 -g -Wall -pthread -lssl -lcrypto -lm 

default: all

all: themyscira

themyscira: themyscira.c dontmodify.c
	$(CC) $^ $(CFLAGS) -o themyscira

clean:
	rm themyscira
