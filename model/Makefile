CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Iinclude -Ithird_party
LDLIBS ?= -lgmpxx -lgmp

N ?= 512
WIDTH ?= 16
INTEGER_WIDTH ?= 2
ROUND ?= 1
SATURATION ?= 1
RADIX_OUT_SCALE ?= 1

VERILATOR ?= verilator
VERILATOR_DIR ?= build/verilator_N$(N)_W$(WIDTH)_I$(INTEGER_WIDTH)_RO$(ROUND)_SAT$(SATURATION)_ROS$(RADIX_OUT_SCALE)

MODEL_ROOT := $(abspath .)
REPO_ROOT := $(abspath ..)
VERILATOR_DIR_ABS := $(abspath $(VERILATOR_DIR))

SRC := $(filter-out src/VerilatorSampleSource.cpp,$(wildcard src/*.cpp))
HEADERS := $(wildcard include/*.hpp)
TEST_SRC := $(wildcard tests/test_*.cpp)
RTL_SRC := $(wildcard ../rtl/*.sv ../rtl/*/*.sv)
VERILATOR_USER_SRC := $(addprefix model/,$(SRC) src/VerilatorSampleSource.cpp)

.PHONY: all test clean

all: fft-gen fft-model fft-verify

fft-gen: fft_gen_main.cpp $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@ $(LDLIBS)

fft-model: fft_model_main.cpp $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@ $(LDLIBS)

fft-verify: fft_verify_main.cpp $(SRC) src/VerilatorSampleSource.cpp $(HEADERS) fft_wrapper.sv $(RTL_SRC)
	mkdir -p $(VERILATOR_DIR)
	cd $(REPO_ROOT) && $(VERILATOR) --cc --exe --build -j 0 \
		--Mdir $(VERILATOR_DIR_ABS) \
		--top-module top -Wno-fatal \
		--trace \
		-GN=$(N) -GWIDTH=$(WIDTH) -GINTEGER_WIDTH=$(INTEGER_WIDTH) \
		-GROUND=$(ROUND) -GSATURATION=$(SATURATION) \
		-GRADIX_OUT_SCALE=$(RADIX_OUT_SCALE) \
		-CFLAGS "-std=c++17 -O2 -I$(MODEL_ROOT)/include -I$(MODEL_ROOT)/third_party -I$(VERILATOR_DIR_ABS)" \
		-LDFLAGS "-lgmpxx -lgmp -lpthread" \
		-o $(MODEL_ROOT)/fft-verify \
		-f rtl/rtl.f model/fft_wrapper.sv \
		model/fft_verify_main.cpp \
		$(VERILATOR_USER_SRC)

test: tests/main.cpp $(TEST_SRC) $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o test $(LDLIBS)
	./test

clean:
	rm -f fft-gen fft-model fft-verify test
	rm -rf build
