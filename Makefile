CC      ?= cc
CFLAGS  ?= -O2 -g -Wall -Wextra
LDFLAGS ?=

all: pktstat

pktstat: src/main.c src/capture.c src/capture.h
	$(CC) $(CFLAGS) -o $@ src/main.c src/capture.c $(LDFLAGS)

# libFuzzer harness for the capture parser: make fuzz CC=clang
fuzz: fuzz/fuzz_capture.c src/capture.c
	$(CC) -g -O1 -fsanitize=fuzzer,address -Isrc -o fuzz_capture fuzz/fuzz_capture.c src/capture.c

test: pktstat
	sh tests/run.sh ./pktstat

clean:
	rm -f pktstat fuzz_capture

.PHONY: all fuzz test clean
