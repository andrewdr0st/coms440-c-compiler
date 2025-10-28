CC = gcc
CFLAGS = -Wall

SRC = main.c lexer.c bitset.c abstractSyntaxTree.c
OBJ = $(SRC:.c=.o)

default: mycc

mycc: $(OBJ)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f mycc *.o *.lexer

