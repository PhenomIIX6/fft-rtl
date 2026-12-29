#include "VerilatorSampleSource.hpp"

#include "ButterflyEvent.hpp"
#include "Complex.hpp"
#include "Fixedpoint.hpp"

#include "Vtop.h"
#include "verilated.h"
#include "verilated_vcd_c.h"

#include <chrono>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using Clock = std::chrono::steady_clock;

constexpr size_t WIDE_WORDS = 4;

void clearWide(VlWide<WIDE_WORDS>& data) {
    for (size_t i = 0; i < WIDE_WORDS; ++i) {
        data.at(i) = 0;
    }
}

void setWideBits(
    VlWide<WIDE_WORDS>& data,
    uint32_t offset,
    uint64_t value,
    uint32_t bits) {
    for (uint32_t i = 0; i < bits; ++i) {
        const uint32_t bitPos = offset + i;
        const size_t word = bitPos / 32;
        const uint32_t bit = bitPos % 32;
        if ((value >> i) & 1ULL) {
            data.at(word) |= (1u << bit);
        } else {
            data.at(word) &= ~(1u << bit);
        }
    }
}

uint64_t getWideBits(
    const VlWide<WIDE_WORDS>& data,
    uint32_t offset,
    uint32_t bits) {
    uint64_t value = 0;
    for (uint32_t i = 0; i < bits; ++i) {
        const uint32_t bitPos = offset + i;
        const size_t word = bitPos / 32;
        const uint32_t bit = bitPos % 32;
        if ((data.at(word) >> bit) & 1u) {
            value |= (uint64_t(1) << i);
        }
    }
    return value;
}

} // namespace

class VerilatorSampleSource::Impl {
public:
    Impl(const model_options_t& modelOptions,
         std::chrono::seconds timeout,
         const std::string& vcdPath)
        : n(static_cast<uint32_t>(modelOptions.common.n)),
          format(modelOptions.common.width, modelOptions.common.intWidth),
          width(static_cast<uint32_t>(modelOptions.common.width)),
          timeout(timeout),
          contextp(std::make_unique<VerilatedContext>()),
          top(std::make_unique<Vtop>(contextp.get())),
          tfp(std::make_unique<VerilatedVcdC>()) {
        char arg0[] = "fft-verilator";
        char* args[] = {arg0, nullptr};
        contextp->commandArgs(1, args);
        contextp->traceEverOn(true);

        if (!vcdPath.empty()) {
            top->trace(tfp.get(), 1);
            tfp->open(vcdPath.c_str());
            if (!tfp->isOpen()) {
                throw std::runtime_error(
                    std::string("cannot open VCD file: ") + vcdPath);
            }
            traceEnabled = true;
        }

        reset();
        deadline = Clock::now() + timeout;
    }

    ~Impl() {
        if (traceEnabled) {
            tfp->close();
        }
    }

    void startFrame(const std::vector<Complex>& frame) {
        if (frame.size() != n) {
            throw std::invalid_argument("verilator source: frame size must be N");
        }

        currentFrame = frameIndex++;
        frameDone = false;
        frameLoaded = true;
        top->m_tready = 1;

        for (const Complex& sample : frame) {
            top->s_tdata = packSample(sample);
            top->s_tvalid = 1;

            while (true) {
                const TickState state = tick();
                if (state.inputAccepted) {
                    break;
                }
            }
        }

        top->s_tvalid = 0;
        clearWide(top->s_tdata);
    }

    std::optional<ButterflyEvent> next() {
        if (!frameLoaded || frameDone) {
            return std::nullopt;
        }

        while (true) {
            const TickState state = tick();
            if (!state.hasWrite) {
                continue;
            }

            ButterflyEvent event{
                state.stage,
                state.subarray,
                state.offset,
                currentFrame,
                cycle,
                unpackSample(state.leftData),
                unpackSample(state.rightData)
            };

            if (state.last) {
                frameDone = true;
                frameLoaded = false;
            }

            return event;
        }
    }

private:
    struct TickState {
        bool inputAccepted = false;
        bool hasWrite = false;
        VlWide<WIDE_WORDS> leftData{};
        VlWide<WIDE_WORDS> rightData{};
        uint32_t stage = 0;
        uint32_t subarray = 0;
        uint32_t offset = 0;
        bool last = false;
    };

    uint32_t n;
    Format format;
    uint32_t width;
    std::chrono::seconds timeout;
    Clock::time_point deadline;
    std::unique_ptr<VerilatedContext> contextp;
    std::unique_ptr<Vtop> top;
    std::unique_ptr<VerilatedVcdC> tfp;
    bool traceEnabled = false;

    uint64_t cycle = 0;
    uint64_t frameIndex = 0;
    uint64_t currentFrame = 0;
    bool frameLoaded = false;
    bool frameDone = false;

    void checkTimeout() const {
        if (Clock::now() >= deadline) {
            throw std::runtime_error("simulation timeout");
        }
    }

    TickState tick(bool check = true) {
        top->clk = 0;
        contextp->timeInc(1);
        top->eval();
        if (traceEnabled) {
            tfp->dump(contextp->time());
        }

        TickState state;
        state.inputAccepted = (top->s_tvalid != 0) && (top->s_tready != 0);

        if ((top->radix_write_left_en != 0) ||
            (top->radix_write_right_en != 0)) {
            state.hasWrite = true;
            state.leftData = top->radix_write_left_data;
            state.rightData = top->radix_write_right_data;
            state.stage = static_cast<uint32_t>(top->radix_stage_r);
            state.subarray = static_cast<uint32_t>(top->radix_stage_subarray);
            state.offset = static_cast<uint32_t>(top->radix_stage_offset);
            state.last = (top->radix_stage_last != 0);
        }

        top->clk = 1;
        contextp->timeInc(1);
        top->eval();
        if (traceEnabled) {
            tfp->dump(contextp->time());
        }

        ++cycle;
        if (check) {
            checkTimeout();
        }
        return state;
    }

    void reset() {
        top->clk = 0;
        top->arst_n = 0;
        top->s_tvalid = 0;
        clearWide(top->s_tdata);
        top->m_tready = 1;

        for (int i = 0; i < 3; ++i) {
            tick(false);
        }

        top->arst_n = 1;
        tick(false);
        cycle = 0;
        frameIndex = 0;
        currentFrame = 0;
        frameLoaded = false;
        frameDone = false;
    }

    uint64_t rawCode(const Fixedpoint& value) const {
        const long signedValue = value.get().get_si();
        uint64_t raw = static_cast<uint64_t>(static_cast<int64_t>(signedValue));
        if (width < 64) {
            raw &= (uint64_t(1) << width) - 1;
        }
        return raw;
    }

    VlWide<WIDE_WORDS> packSample(const Complex& sample) const {
        VlWide<WIDE_WORDS> result{};
        const uint64_t re = rawCode(sample.re);
        const uint64_t im = rawCode(sample.im);
        setWideBits(result, width, re, width);
        setWideBits(result, 0, im, width);
        return result;
    }

    Complex unpackSample(const VlWide<WIDE_WORDS>& data) const {
        const uint64_t re = getWideBits(data, width, width);
        const uint64_t im = getWideBits(data, 0, width);
        return Complex(Fixedpoint(re, format), Fixedpoint(im, format));
    }
};

VerilatorSampleSource::VerilatorSampleSource(
    const model_options_t& modelOptions,
    std::chrono::seconds timeout,
    const std::string& vcdPath)
    : impl(std::make_unique<Impl>(modelOptions, timeout, vcdPath)) {}

VerilatorSampleSource::~VerilatorSampleSource() = default;

void VerilatorSampleSource::startFrame(const std::vector<Complex>& frame) {
    impl->startFrame(frame);
}

std::optional<ButterflyEvent> VerilatorSampleSource::next() {
    return impl->next();
}
