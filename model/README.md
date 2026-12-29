# fft-rtl software model

C++17 reference model, test-signal generator and Verilator-based verifier for
the `rtl/` FFT core. The fixed-point arithmetic mirrors the RTL datapath:
`WIDTH` bits per component, `INTEGER_WIDTH` integer bits (sign included) and
`WIDTH - INTEGER_WIDTH` fractional bits.

The model provides three command-line tools:

| Tool | Purpose |
|------|---------|
| `fft-gen` | Generates complex fixed-point input frames in hex format. |
| `fft-model` | Runs the software FFT reference model and writes hex output. |
| `fft-verify` | Runs `fft-model` and the Verilator RTL model side by side, compares every butterfly event and writes a report. |

## Requirements

- C++17 compiler and GNU Make
- GNU MP (`libgmp`, `gmpxx`)
- Verilator (only for `fft-verify`)
- CLI11 and doctest are vendored in `third_party/`

## Build

Run from the repository root:

```bash
make -C model all     # fft-gen, fft-model, fft-verify
make -C model test    # build and run doctest unit tests
make -C model clean   # remove binaries, test binary and Verilator build dir
```

`fft-verify` is built through Verilator. Its RTL parameters are Make variables:

| Variable | Default | Description |
|----------|---------|-------------|
| `N` | `512` | FFT length, power of two |
| `WIDTH` | `16` | Bits per component |
| `INTEGER_WIDTH` | `2` | Integer bits including sign |
| `ROUND` | `1` | `0` — truncate after butterfly, `1` — round to nearest even |
| `SATURATION` | `1` | `1` — saturation enabled, `0` — disabled |
| `RADIX_OUT_SCALE` | `1` | Right shift after butterfly |

Verilator outputs are placed in
`model/build/verilator_N<N>_W<WIDTH>_I<INTEGER_WIDTH>_RO<ROUND>_SAT<SATURATION>_ROS<RADIX_OUT_SCALE>/`,
so different parameter sets do not overwrite each other:

```bash
make -C model fft-verify N=8 WIDTH=16 INTEGER_WIDTH=2 \
    ROUND=1 SATURATION=1 RADIX_OUT_SCALE=1
```

The RTL testbench wrapper is `model/fft_wrapper.sv`; it exposes the data
stream and the internal radix RAM write signals used by the verifier.

## Tools

### `fft-gen`

Generates `frames * N` complex samples. Periodic signals are complex
quadrature signals: the real part is the selected waveform and the imaginary
part is the same waveform shifted by a quarter period. `random` generates
independent real and imaginary components.

Required options:

| Option | Description |
|--------|-------------|
| `-p, --pattern <name>` | `sine`, `square`, `triangle`, `sawtooth` or `random` |
| `-f, --frames <K>` | Number of frames, `>= 1` |
| `-n, --n <N>` | FFT length / frame length, power of two `>= 2` |
| `--width <bits>` | Bits per component, `8..64` |
| `--int-width <bits>` | Integer bits including sign, `1..width-1` |
| `-o, --output <FILE>` | Output hex file (overwritten) |

Signal options and defaults:

| Option | Patterns | Default | Description |
|--------|----------|---------|-------------|
| `--freq <F>` | periodic | `0.1` | Frequency in cycles per sample, `[0, 0.5)` |
| `--amp <A>` | periodic | `0.5` | Amplitude as a fraction of full scale, `(0, 1]` |
| `--phase <rad>` | periodic | `0` | Initial phase in radians |
| `--offset <value>` | periodic | `0` | DC offset in fixed-point units |
| `--duty <D>` | `square` | `0.5` | Duty cycle, `(0, 1)` |
| `--direction <dir>` | `sawtooth` | `rising` | `rising` or `falling` |
| `--distribution <name>` | `random` | `uniform` | `uniform` or `gaussian` |
| `--scale <S>` | `random` | `0.5` | Noise scale as a fraction of full scale, `>= 0` |
| `--mean <value>` | `random` | `0` | Noise mean in fixed-point units |
| `--seed <S>` | `random` | `1` | Unsigned 64-bit random seed |

Example:

```bash
./model/fft-gen --pattern sine --freq 0.125 --amp 0.5 --phase 0 \
    --offset 0 --frames 1 --n 8 --width 16 --int-width 2 \
    -o model/examples/sine_n8.hex
```

### `fft-model`

Runs the reference FFT model for each input frame and writes the result in the
same hex format. On success it prints nothing; on error it prints `error: ...`
to stderr and exits with a non-zero status.

Required options: `-i, --input <FILE>`, `-o, --output <FILE>`,
`--twiddle-file <FILE>`, `-n, --n <N>` (power of two `>= 8`),
`-f, --frames <K>`, `--width <bits>`, `--int-width <bits>`.

Additional options:

| Option | Default | Description |
|--------|---------|-------------|
| `--truncate` | off | Truncate fractional bits instead of round-to-nearest-even |
| `--no-saturation` | off | Disable saturation after butterfly |
| `--radix-out-scale <N>` | `1` | Right shift after butterfly, `>= 0` |

Example:

```bash
./model/fft-model --input model/examples/sine_n8.hex \
    --twiddle-file model/examples/twiddle_factors_n8_w16_i2.bin \
    --n 8 --frames 1 --width 16 --int-width 2 \
    -o /tmp/model_out.hex
```

### `fft-verify`

Accepts all `fft-model` options plus:

| Option | Default | Description |
|--------|---------|-------------|
| `--sim <name>` | `verilator` | Simulator (`questa` is parsed but not supported yet) |
| `--report <FILE>` | `verify_report.json` | Report file path; the report format is plain text |
| `--vcd <FILE>` | off | Write a VCD waveform trace to `FILE` |
| `--timeout <seconds>` | `600` | Real-time simulation timeout |
| `--metrics` | off | Accepted by the CLI, but metrics are not implemented yet |

The verifier compares every butterfly event (`stage`, `subarray`, `offset`,
`left`/`right`, `re`/`im`) between `FftModel` and `VerilatorSampleSource`. On
success it prints:

```text
PASS
  frames:     1
  butterflies:12
```

The report contains one `mismatch ...` or `count_mismatch ...` line per
difference and a final `summary ...` line.

To write a VCD waveform trace, pass the `--vcd` option:

```bash
./model/fft-verify --input model/examples/sine_n8.hex \
    --twiddle-file model/examples/twiddle_factors_n8_w16_i2.bin \
    --n 8 --frames 1 --width 16 --int-width 2 --report /tmp/verify_report.txt \
    --vcd wave.vcd
gtkwave wave.vcd
```

**Important:** the RTL ROM reads `./twiddle_factors.bin` relative to the
current working directory. It must contain the twiddle table for the same
`N`, `WIDTH` and `INTEGER_WIDTH` as the Verilator build and the model. The
`--twiddle-file` option is used by the C++ model source, so both files must
match.

## File formats

### Hex sample file

Each line contains two hexadecimal tokens `re im`. Each token uses
`ceil(WIDTH / 4)` hex digits, MSB first, and represents a two's-complement
fixed-point number with `INTEGER_WIDTH` integer bits. Input must contain
exactly `frames * N` lines. For example, `Q2.14` (width 16, integer width 2)
uses four hex digits per component:

```text
0000 4000
2d41 2d41
```

### Twiddle ROM initialization file

`N / 4 + 1` lines, one per ROM entry. Each line is a binary string of
`2 * WIDTH` characters: `WIDTH` bits for the real component followed by
`WIDTH` bits for the imaginary component, MSB first, in the same fixed-point
format. The file is generated by `sw/twiddle_factors_rom_generate.c`; the root
Makefile builds and runs it:

```bash
# tw_file_gen.out caches compile-time parameters, so remove it when changing N/WIDTH
rm -f tw_file_gen.out twiddle_factors.bin
make prepare N=8 WIDTH=16 INTEGER_WIDTH=2
```

For the examples below, a ready-made table is included as
`model/examples/twiddle_factors_n8_w16_i2.bin`.

## Examples

`model/examples/` contains small one-frame `N=8`, `WIDTH=16`,
`INTEGER_WIDTH=2` inputs generated by `fft-gen`:

| File | Contents |
|------|----------|
| `sine_n8.hex` | sine, `--freq 0.125 --amp 0.5` |
| `square_n8.hex` | square, `--freq 0.125 --duty 0.5` |
| `triangle_n8.hex` | triangle, `--freq 0.125` |
| `sawtooth_n8.hex` | sawtooth, `--freq 0.125 --direction rising` |
| `random_n8.hex` | uniform random, `--seed 42` |
| `sine_n8_expected.hex` | `fft-model` output for `sine_n8.hex` |
| `twiddle_factors_n8_w16_i2.bin` | twiddle table for `N=8`, `WIDTH=16`, `INTEGER_WIDTH=2` |

Run the reference model on the sine example and compare with the expected
output:

```bash
./model/fft-model --input model/examples/sine_n8.hex \
    --twiddle-file model/examples/twiddle_factors_n8_w16_i2.bin \
    --n 8 --frames 1 --width 16 --int-width 2 \
    -o /tmp/model_out.hex

diff -u model/examples/sine_n8_expected.hex /tmp/model_out.hex
```

Run the verifier from the repository root (the RTL reads
`./twiddle_factors.bin` from the current directory):

```bash
make -C model fft-verify N=8 WIDTH=16 INTEGER_WIDTH=2 \
    ROUND=1 SATURATION=1 RADIX_OUT_SCALE=1

cp model/examples/twiddle_factors_n8_w16_i2.bin twiddle_factors.bin

./model/fft-verify --input model/examples/sine_n8.hex \
    --twiddle-file model/examples/twiddle_factors_n8_w16_i2.bin \
    --n 8 --frames 1 --width 16 --int-width 2 \
    --sim verilator --report /tmp/verify_report.txt --timeout 600
```

`twiddle_factors.bin` is gitignored; regenerate it whenever the Verilator
parameters change.

## Tests

`make -C model test` builds `model/test` and runs doctest. Tests cover
fixed-point and complex arithmetic, rounding/truncation factories, twiddle ROM
expansion, all signal patterns, CLI options, hex I/O, the generator pipeline,
report formatting, the verifier and `FftModel`.

## Notes and limitations

- `--metrics` is not implemented and throws an error.
- Only the `verilator` simulator is supported; `--sim questa` is rejected at
  runtime.
- The `--level` generator option is currently parsed but the constant signal
  pattern is not registered.
- The verification report is a text file even though the default path is
  `verify_report.json`.
