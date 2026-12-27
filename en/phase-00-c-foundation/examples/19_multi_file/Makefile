# Makefile for the multi-file stack demo
# A rule looks like:
#   target: dependencies
#   <TAB>command
# 'make' rebuilds only what changed.

CC     = gcc
CFLAGS = -Wall -Wextra -g

stack_demo: main.o stack.o
	$(CC) $(CFLAGS) main.o stack.o -o stack_demo

# each .o is compiled separately (-c = compile only, don't link)
main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c

stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c

clean:
	rm -f *.o stack_demo
