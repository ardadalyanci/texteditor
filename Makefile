CC = gcc
CFLAGS = -Wall -Wextra

texteditor: main.c texteditor.c
	$(CC) $(CFLAGS) -o texteditor main.c texteditor.c

clean:
	rm -f texteditor
