# Phase 8 Makefile
#   make          -> প্রতিটি উদাহরণ ও সমাধান build/-এ বানাও
#   make test     -> build, তারপর সব চালাও (ইনস্টল থাকলে প্রতিটি প্রোগ্রাম valgrind-এর অধীনে চলে)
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
# Linked list পুরোটাই মেমরি নিয়ে, তাই প্রায় সবকিছু valgrind-এর অধীনে চলে।
HEAVY = build/17_hash_flooding build/06_probing_compare build/p28_design_hashmap build/p29_design_hashset_double build/p33_cuckoo_hashing build/p24_count_distinct_substrings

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
