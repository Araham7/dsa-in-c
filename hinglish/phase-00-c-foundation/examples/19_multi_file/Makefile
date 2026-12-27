# multi-file stack demo ke liye Makefile
# Ek rule aisa dikhta hai:
#   target: dependencies
#   <TAB>command
# 'make' sirf badla hua dobara banata hai.

CC     = gcc
CFLAGS = -Wall -Wextra -g

stack_demo: main.o stack.o
	$(CC) $(CFLAGS) main.o stack.o -o stack_demo

# har .o alag se compile hota hai (-c = sirf compile, link nahi)
main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c

stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c

clean:
	rm -f *.o stack_demo
