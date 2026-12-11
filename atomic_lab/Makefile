CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -O2 -Iinclude

CORE_SRCS := \
	src/core/ChemicalElement.cpp \
	src/core/ElementDatabase.cpp \
	src/core/IsotopeDatabase.cpp \
	src/core/AtomState.cpp \
	src/core/VariationAnalyzer.cpp \
	src/core/ExperimentHistory.cpp

TEST_BIN := build/test_atomic_lab

.PHONY: all test clean

all: test

$(TEST_BIN): $(CORE_SRCS) tests/test_atomic_lab.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -rf build
