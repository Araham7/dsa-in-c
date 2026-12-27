# একাধিক ফাইলের stack ডেমোর জন্য Makefile
# একটি নিয়ম এরকম দেখায়:
#   target: dependencies
#   <TAB>command
# 'make' শুধু বদলানোটাই আবার বানায়।

CC     = gcc
CFLAGS = -Wall -Wextra -g

stack_demo: main.o stack.o
	$(CC) $(CFLAGS) main.o stack.o -o stack_demo

# প্রতিটি .o আলাদা কম্পাইল হয় (-c = শুধু কম্পাইল, লিংক নয়)
main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c

stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c

clean:
	rm -f *.o stack_demo
