# Phase 0 Makefile
#   make          -> প্রতিটি উদাহরণ ও সমাধান build/-এ বানাও
#   make test     -> বিল্ড করো, তারপর সব চালাও (valgrind থাকলে তাতে)
#   make clean    -> build/ মুছে ফেলো
#
# প্যাটার্ন নিয়ম  build/%: examples/%.c  মানে "build/X বানাতে examples/X.c কম্পাইল করো"

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g
LDLIBS  = -lm

EX_SRC  = $(wildcard examples/*.c)
SOL_SRC = $(wildcard solutions/*.c)
EX_BIN  = $(patsubst examples/%.c,build/%,$(EX_SRC))
SOL_BIN = $(patsubst solutions/%.c,build/%,$(SOL_SRC))

all: $(EX_BIN) $(SOL_BIN) build/stack_demo

build:
	mkdir -p build

build/%: examples/%.c | build
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

build/%: solutions/%.c | build
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

build/stack_demo: examples/19_multi_file/main.c examples/19_multi_file/stack.c examples/19_multi_file/stack.h | build
	$(CC) $(CFLAGS) examples/19_multi_file/main.c examples/19_multi_file/stack.c -o $@

VALGRIND := $(shell command -v valgrind 2>/dev/null)
ifdef VALGRIND
RUN = valgrind -q --leak-check=full --error-exitcode=9
endif

test: all
	@fail=0; for b in $(EX_BIN) $(SOL_BIN) build/stack_demo; do \
	  if $(RUN) ./$$b > /dev/null 2>&1; then echo "PASS  $$b"; \
	  else echo "FAIL  $$b"; fail=1; fi; \
	done; exit $$fail

clean:
	rm -rf build

.PHONY: all test clean
