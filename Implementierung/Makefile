CFLAGS=-O3 -std=c11 -g -Wall -Wextra

all: main
main: implementations/mainimpl.c implementations/naive.c bitmapfile.c benchmarking.c coloring.c main.c
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f main
