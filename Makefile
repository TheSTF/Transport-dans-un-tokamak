CC      := gcc
PYTHON  := $(shell test -x .venv/bin/python && echo .venv/bin/python || echo python3)
GIT_REV := $(shell git describe --always --dirty 2>/dev/null || echo unknown)
WARN    := -std=c11 -Wall -Wextra -Werror -Wpedantic
DEPFLAGS := -MMD -MP
CFLAGS  := $(WARN) $(DEPFLAGS) -O2 -Iinclude
ASAN    := $(WARN) -g -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -Iinclude
LDFLAGS := -lm

LIB_SRC := $(wildcard src/*.c)
LIB_OBJ := $(LIB_SRC:.c=.o)
ALL_DEP := $(LIB_OBJ:.o=.d) tokamak_cli.d test_s1.d

.PHONY: all test asan figures clean FORCE

all: tokamak_cli

# Stamp file mis a jour uniquement si le hash ou l'etat dirty de Git change
.git_hash: FORCE
	@printf '%s' '$(GIT_REV)' > .git_hash.tmp
	@cmp -s .git_hash.tmp .git_hash 2>/dev/null && rm -f .git_hash.tmp || mv .git_hash.tmp .git_hash

src/io.o: src/io.c .git_hash
	$(CC) $(CFLAGS) -DGIT_HASH=\"$(GIT_REV)\" -c -o $@ $<

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

tokamak_cli: $(LIB_OBJ) apps/tokamak_cli.c
	$(CC) $(CFLAGS) -MF tokamak_cli.d -o $@ $(LIB_OBJ) apps/tokamak_cli.c $(LDFLAGS)

test_s1: $(LIB_OBJ) tests/test_s1.c
	$(CC) $(CFLAGS) -MF test_s1.d -o $@ $(LIB_OBJ) tests/test_s1.c $(LDFLAGS)

test: test_s1
	./test_s1

asan: .git_hash
	$(CC) $(ASAN) -DGIT_HASH=\"$(GIT_REV)\" -o test_s1_asan $(LIB_SRC) tests/test_s1.c $(LDFLAGS)
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 ./test_s1_asan

figures: tokamak_cli
	./tokamak_cli
	$(PYTHON) scripts/plot_mask.py

clean:
	rm -f $(LIB_OBJ) $(ALL_DEP) .git_hash .git_hash.tmp tokamak_cli test_s1 test_s1_asan

-include $(ALL_DEP)
