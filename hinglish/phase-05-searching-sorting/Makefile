# Phase 5 Makefile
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
HEAVY = build/02_binary_search_iterative build/04_rotated_array build/07_elementary_sorts build/18_sort_benchmark \
        build/11_quick_sort build/p04_search_rotated build/p07_search_2d_matrix build/p11_mountain_array \
        build/p12_nth_root build/p15_aggressive_cows build/p16_book_allocation build/p18_kth_smallest_matrix \
        build/p20_k_sorted_insertion build/p22_count_inversions build/p24_iterative_quicksort build/p29_largest_number \
        build/p38_min_swaps_to_sort build/p10_median_two_sorted build/p19_bubble_passes build/p36_reverse_pairs \
        build/10_count_inversions build/p30_min_platforms build/p35_smallest_difference build/p28_radix_strings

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
