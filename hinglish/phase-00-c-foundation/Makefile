# Phase 0 Makefile
#   make          -> har example aur solution ko build/ mein banao
#   make test     -> build karo, phir sab chalao (valgrind ho to uske under)
#   make clean    -> build/ mitao
#
# Pattern rule  build/%: examples/%.c  ka matlab "build/X banane ke liye examples/X.c compile karo"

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
