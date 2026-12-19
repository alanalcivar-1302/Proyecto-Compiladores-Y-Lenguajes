# Makefile del compilador de MiniLang:  make   ·   make limpiar
CC = gcc
CFLAGS = -Wall -g
OBJS = minilang.tab.o lex.yy.o ast.o tabla.o tac.o generador.o optimizador.o main.o

mlc: $(OBJS)
	$(CC) $(CFLAGS) -o mlc $(OBJS)

minilang.tab.c minilang.tab.h: minilang.y
	bison -d -Wall minilang.y

lex.yy.c: minilang.l minilang.tab.h
	flex minilang.l

%.o: %.c minilang.tab.h comun.h ast.h tabla.h tac.h
	$(CC) $(CFLAGS) -c $<

limpiar:
	rm -f mlc *.o lex.yy.c minilang.tab.c minilang.tab.h minilang.output
