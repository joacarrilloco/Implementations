# make test   build and run every tests/*_test.cpp
# make clean  delete the built tests

CXXFLAGS = -std=c++20 -Wall -Wextra -g -fsanitize=undefined -fno-sanitize-recover
TESTS = $(patsubst tests/%.cpp,build/%,$(wildcard tests/*_test.cpp))

test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

build/%: tests/%.cpp $(wildcard */*.hpp) Makefile
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf build

.PHONY: test clean
