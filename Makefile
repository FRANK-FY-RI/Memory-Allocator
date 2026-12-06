CXX := g++
CXXFLAGS := -std=c++17 -Wall -Werror -Iinclude
GTEST_FLAGS := -lgtest_main -lgtest 

TEST_SOURCES := tests/allocation_test.cpp
TEST_BINARY := allocation_test

.PHONY: all test clean

all: $(TEST_BINARY)

$(TEST_BINARY): $(TEST_SOURCES) include/memory.hpp include/pool_allocator.hpp
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) $(GTEST_FLAGS) -o $@

test: $(TEST_BINARY)
	./$(TEST_BINARY)

clean:
	rm -f $(TEST_BINARY)
