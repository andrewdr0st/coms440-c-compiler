CC = gcc
CFLAGS = -Wall

SRC = main.c lexer.c parser.c bitset.c abstractSyntaxTree.c astStack.c operators.c types.c varTable.c codeGen.c
OBJ = $(SRC:.c=.o)

default: mycc

mycc: $(OBJ)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f mycc *.o *.lexer

