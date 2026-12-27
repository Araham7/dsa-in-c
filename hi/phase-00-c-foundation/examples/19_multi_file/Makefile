# कई फ़ाइलों वाले stack डेमो के लिए Makefile
# एक नियम ऐसा दिखता है:
#   target: dependencies
#   <TAB>command
# 'make' सिर्फ़ बदला हुआ दोबारा बनाता है।

CC     = gcc
CFLAGS = -Wall -Wextra -g

stack_demo: main.o stack.o
	$(CC) $(CFLAGS) main.o stack.o -o stack_demo

# हर .o अलग से कंपाइल होता है (-c = सिर्फ़ कंपाइल, लिंक नहीं)
main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c

stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c

clean:
	rm -f *.o stack_demo
