CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Iinclude -Ithird_party
LDLIBS ?= -lgmpxx -lgmp

SRC := $(wildcard src/*.cpp)
TEST_SRC := $(wildcard tests/test_*.cpp)

.PHONY: all test clean

all: fft-gen fft-model

fft-gen: fft_gen_main.cpp $(SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

fft-model: fft_model_main.cpp $(SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

test: tests/main.cpp $(TEST_SRC) $(SRC)
	$(CXX) $(CXXFLAGS) $^ -o test $(LDLIBS)
	./test

clean:
	rm -f fft-gen fft-model test
