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
VERILATOR_ROOT ?= $(shell $(VERILATOR) --getenv VERILATOR_ROOT)
VERILATOR_INCLUDE ?= $(VERILATOR_ROOT)/include
VERILATOR_DIR ?= build/verilator_N$(N)_W$(WIDTH)_I$(INTEGER_WIDTH)_RO$(ROUND)_SAT$(SATURATION)_ROS$(RADIX_OUT_SCALE)

SRC := $(filter-out src/VerilatorSampleSource.cpp,$(wildcard src/*.cpp))
HEADERS := $(wildcard include/*.hpp)
TEST_SRC := $(wildcard tests/test_*.cpp)
RTL_SRC := $(wildcard ../rtl/*.sv ../rtl/*/*.sv)

VERILATOR_FLAGS := \
	--cc --Mdir $(abspath $(VERILATOR_DIR)) -Wno-fatal --top-module top \
	-GN=$(N) -GWIDTH=$(WIDTH) -GINTEGER_WIDTH=$(INTEGER_WIDTH) \
	-GROUND=$(ROUND) -GSATURATION=$(SATURATION) \
	-GRADIX_OUT_SCALE=$(RADIX_OUT_SCALE) \
	-f rtl/rtl.f model/fft_wrapper.sv

.PHONY: all test clean

all: fft-gen fft-model fft-verify

fft-gen: fft_gen_main.cpp $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@ $(LDLIBS)

fft-model: fft_model_main.cpp $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@ $(LDLIBS)

$(VERILATOR_DIR)/Vtop.h: fft_wrapper.sv $(RTL_SRC)
	mkdir -p $(VERILATOR_DIR)
	cd .. && $(VERILATOR) $(VERILATOR_FLAGS)

$(VERILATOR_DIR)/libVtop.a: $(VERILATOR_DIR)/Vtop.h
	$(MAKE) -C $(VERILATOR_DIR) -f Vtop.mk libVtop.a libverilated.a

$(VERILATOR_DIR)/verilated_vcd_c.o: $(VERILATOR_INCLUDE)/verilated_vcd_c.cpp
	$(CXX) $(CXXFLAGS) \
		-I$(VERILATOR_DIR) -isystem $(VERILATOR_INCLUDE) \
		-isystem $(VERILATOR_INCLUDE)/vltstd \
		-DVERILATOR=1 -DVM_TRACE=0 -DVM_TRACE_VCD=0 \
		-DVM_TRACE_FST=0 -DVM_TRACE_SAIF=0 -DVM_COVERAGE=0 \
		-DVM_SC=0 -DVM_TIMING=0 \
		-c $< -o $@

src/VerilatorSampleSource.o: src/VerilatorSampleSource.cpp $(HEADERS) $(VERILATOR_DIR)/Vtop.h
	$(CXX) $(CXXFLAGS) \
		-I$(VERILATOR_DIR) -isystem $(VERILATOR_INCLUDE) \
		-isystem $(VERILATOR_INCLUDE)/vltstd \
		-DVERILATOR=1 -DVM_TRACE=0 -DVM_TRACE_VCD=0 \
		-DVM_TRACE_FST=0 -DVM_TRACE_SAIF=0 -DVM_COVERAGE=0 \
		-DVM_SC=0 -DVM_TIMING=0 \
		-c $< -o $@

fft-verify: fft_verify_main.cpp $(SRC) $(HEADERS) src/VerilatorSampleSource.o $(VERILATOR_DIR)/libVtop.a $(VERILATOR_DIR)/libverilated.a $(VERILATOR_DIR)/verilated_vcd_c.o
	$(CXX) $(CXXFLAGS) fft_verify_main.cpp $(SRC) \
		src/VerilatorSampleSource.o \
		$(VERILATOR_DIR)/libVtop.a $(VERILATOR_DIR)/libverilated.a \
		$(VERILATOR_DIR)/verilated_vcd_c.o \
		-o $@ $(LDLIBS) -lpthread

test: tests/main.cpp $(TEST_SRC) $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o test $(LDLIBS)
	./test

clean:
	rm -f fft-gen fft-model fft-verify test
	rm -f src/VerilatorSampleSource.o
	rm -rf build
