# Phase 3 Makefile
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
HEAVY = build/p10_three_sum build/p18_min_window_substring build/p36_repeated_dna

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
