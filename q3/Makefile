CFLAGS = -std=c99 -Wall -Wextra -O2
editor: main.o stack.o
	$(CC) $(CFLAGS) main.o stack.o -o editor
main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c
stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c
clean:
	rm -f *.o editor
