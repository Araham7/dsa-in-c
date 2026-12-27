# Phase 10 Makefile
#   make          -> har example aur solution ko build/ mein banao
#   make test     -> build, phir sab chalao (installed ho to har program valgrind ke neeche chalta hai)
#   make clean    -> build/ mitao

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g
LDLIBS  = -lm

EX_SRC  = $(wildcard examples/*.c)
SOL_SRC = $(wildcard solutions/*.c)
EX_BIN  = $(patsubst examples/%.c,build/%,$(EX_SRC))
SOL_BIN = $(patsubst solutions/%.c,build/%,$(SOL_SRC))

all: $(EX_BIN) $(SOL_BIN)

build:
	mkdir -p build

build/%: examples/%.c | build
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

build/%: solutions/%.c | build
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

# Timing-heavy programs BINA valgrind ke chalte hain (valgrind code ko ~50x dheema kar deta hai).
# Linked lists poori tarah memory ke baare mein hain, isliye lagbhag sab kuch valgrind ke neeche chalta hai.
HEAVY = build/p24_city_fewest_neighbours build/p28_connect_points build/p17_equality_equations build/10_floyd_warshall build/p34_make_strongly_connected

VALGRIND := $(shell command -v valgrind 2>/dev/null)
ifdef VALGRIND
RUN = valgrind -q --leak-check=full --error-exitcode=9
endif

test: all
	@fail=0; for b in $(EX_BIN) $(SOL_BIN); do \
	  case " $(HEAVY) " in *" $$b "*) runner="";; *) runner="$(RUN)";; esac; \
	  if QUICK=1 $$runner ./$$b > /dev/null 2>&1; then echo "PASS  $$b"; \
	  else echo "FAIL  $$b"; fail=1; fi; \
	done; exit $$fail

clean:
	rm -rf build

.PHONY: all test clean
