.PHONY: all clean test benchmark measure analyze examples

CC = cc
CPPFLAGS = -Iinclude
CFLAGS = -std=c2x -O2 -Wall -Wextra -Wpedantic
TARGET = a.out
LIBRARY = build/libproject.a
MODULES = $(filter-out src/main.c,$(wildcard src/*.c))
OBJECTS = $(patsubst src/%.c,build/%.o,$(MODULES))
TESTS = $(patsubst tests/testing_%.c,test_%,$(wildcard tests/testing_*.c))

.PHONY: $(TESTS)

all: houses

build:
	mkdir -p build

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(LIBRARY): $(OBJECTS)
	$(AR) rcs $@ $^

$(TARGET): build/main.o $(LIBRARY)
	$(CC) $(CFLAGS) $^ -o $@

houses: $(TARGET)
	ln -sf $(TARGET) houses

$(TESTS): test_%: tests/testing_%.c tests/test.h $(LIBRARY)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIBRARY) -o build/$@
	./build/$@

test: houses $(TESTS)
	sh tests/check.sh

build/benchmark_runner: benchmark/benchmark.c $(LIBRARY)
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -o $@

benchmark: build/benchmark_runner
	./build/benchmark_runner > benchmark/benchmark_results.csv

measure: benchmark

analyze:
	python3 benchmark/analyze.py benchmark/benchmark_results.csv

examples: houses
	./houses -P -i input.csv -o input.txt
	./houses -s -i input.csv -o sort.csv
	./houses -P -i sort.csv -o output.txt

clean:
	rm -rf build
	rm -f a.out houses

-include $(wildcard build/*.d)
