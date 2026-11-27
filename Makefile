CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
PYTHON = python3
SOURCES = src/main.c src/lexer.c src/parser.c src/ast_gen.c src/type_checker.c src/symbol_table.c src/lib.c
HEADERS = $(wildcard src/*.h)

.PHONY: all test clean

all: fun

fun: $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $@

test: fun
	$(PYTHON) tests/run_tests.py

clean:
	rm -f fun
