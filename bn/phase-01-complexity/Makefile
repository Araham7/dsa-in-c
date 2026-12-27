# Phase 1 Makefile
#   make          -> প্রতিটি উদাহরণ ও সমাধান build/-এ বানাও
#   make test     -> বিল্ড করো, তারপর সব চালাও (QUICK=1 সময়-ডেমো ছোট রাখে;
#                    valgrind থাকলে তাতে)
#   make clean    -> build/ মুছে ফেলো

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

# সময়-ভারী প্রোগ্রাম valgrind ছাড়া চলে (valgrind কোডকে ~50x ধীর করে)।
HEAVY = build/06_timing_clock build/07_max_subarray_three_ways build/12_hidden_costs \
        build/03_loop_patterns build/p14_harmonic build/p13_sqrt_loop build/p01_bigO_constants \
        build/p25_unequal_split build/p30_growth_policies build/p08_nested_square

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
