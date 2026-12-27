# Phase 4 Makefile
#   make          -> har example aur solution ko build/ mein banao
#   make test     -> build, phir sab chalao (halke programs valgrind ke neeche chalte hain
#                    agar installed ho; bhaari number crunching seedha chalta hai)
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
HEAVY = build/06_climbing_stairs_memo build/14_n_queens build/p08_ackermann_nested build/p11_friends_pairing \
        build/p17_count_subsequences_sum_k build/p20_partition_k_equal build/p22_permutations_duplicates \
        build/p23_kth_permutation build/p26_combination_sum2 build/p28_n_queens_boards build/p29_sudoku_puzzles \
        build/p34_palindrome_partitioning build/p35_graph_coloring build/p10_domino_tiling build/p18_string_subsequences \
        build/p24_combinations_nk build/p21_permutations_string build/p13_binary_no_consecutive_ones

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
