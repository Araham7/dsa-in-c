# Phase 2 Makefile
#   make          -> हर उदाहरण और समाधान को build/ में बनाएँ
#   make test     -> build, फिर सब चलाएँ (हल्के प्रोग्राम valgrind के अंतर्गत चलते हैं
#                    अगर इंस्टॉल हो; भारी संख्या-गणना सीधे चलती है)
#   make clean    -> build/ हटाएँ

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

# भारी समय-माप वाले प्रोग्राम बिना valgrind के चलते हैं (valgrind कोड को ~50x धीमा कर देता है)।
HEAVY = build/05_primes_sieve build/15_bitset build/p10_sieve build/p13_perfect_numbers \
        build/p15_goldbach build/p16_spf_queries build/p20_ncr_mod build/p32_count_bits_dp \
        build/p34_gray_code build/p14_euler_phi build/10_combinatorics build/p24_count_set_bits \
        build/p33_subsets_bitmask build/p12_count_sum_divisors build/p17_trailing_zeros_factorial build/p04_armstrong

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
