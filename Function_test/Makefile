CC = gcc
CFLAGS = -g3 -Wall
EXE = posix
$(EXE) : posix.c
	$(CC) $(CFLAGS) -o $@ $<

all: $(EXE)

clean : 
	rm *.o $(EXE)

PHONY: clean 