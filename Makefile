CC = clang
CFLAGS =

project_flags = -std=c17 -D_POSIX_C_SOURCE=200809L -Isrc -MMD -MP \
	-Wall -Wextra -Wshadow
debug_flags = -g -O0 -fno-omit-frame-pointer \
	-fsanitize=address,undefined -fno-sanitize-recover=all
release_flags = -O2
libraries = -lcurl

sources = $(wildcard src/*.c)
debug_objects = $(sources:src/%.c=build/debug/%.o)
release_objects = $(sources:src/%.c=build/release/%.o)
library_objects = $(filter-out build/debug/main.o,$(debug_objects))
tests = $(patsubst tests/%.c,build/debug/%,$(wildcard tests/test_*.c))

.PHONY: debug release test clean

debug: build/debug/cmetro

release: build/release/cmetro

test: $(tests)
	@set -e; for test in $(tests); do echo "$$test"; ./$$test; done

clean:
	rm -rf build

build/debug/cmetro: $(debug_objects)
	$(CC) $(debug_flags) $(CFLAGS) $^ $(libraries) -o $@

build/release/cmetro: $(release_objects)
	$(CC) $(release_flags) $(CFLAGS) $^ $(libraries) -o $@

build/debug/test_%: tests/test_%.c $(library_objects) | build/debug
	$(CC) $(project_flags) $(debug_flags) $(CFLAGS) \
		$< $(library_objects) $(libraries) -o $@

build/debug/%.o: src/%.c | build/debug
	$(CC) $(project_flags) $(debug_flags) $(CFLAGS) -c $< -o $@

build/release/%.o: src/%.c | build/release
	$(CC) $(project_flags) $(release_flags) $(CFLAGS) -c $< -o $@

build/debug build/release:
	mkdir -p $@

-include $(wildcard build/*/*.d)
