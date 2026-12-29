#include "VerifierOptions.hpp"

#include <limits>

void VerifierOptions::addTo(CLI::App& app) {
    modelOptions.addTo(app);

    app.add_flag("--metrics", metrics,
                 "Collect and report metrics")
        ->group("Verifier options");

    app.add_option("--sim", simulator,
                   "Simulator. Values: verilator, questa")
        ->default_val("verilator")
        ->capture_default_str()
        ->type_name("name")
        ->check(CLI::IsMember({"questa", "verilator"}))
        ->group("Verifier options");

    app.add_option("--report", reportPath,
                   "Report file path")
        ->default_val("verify_report.json")
        ->capture_default_str()
        ->type_name("FILE")
        ->group("Verifier options");

    app.add_option("--vcd", vcdPath,
                   "Write a VCD waveform trace to FILE")
        ->type_name("FILE")
        ->group("Verifier options");

    app.add_option("--timeout", timeoutSeconds,
                   "Simulation timeout in seconds")
        ->default_val(600)
        ->capture_default_str()
        ->type_name("seconds")
        ->check(CLI::Range(1u, std::numeric_limits<uint32_t>::max()))
        ->group("Verifier options");
}

verify_options_t VerifierOptions::get() const {
    verify_options_t result;
    result.model = modelOptions.get();
    result.verifier.metrics = metrics;
    result.verifier.simulator = simulator;
    result.verifier.reportPath = reportPath;
    result.verifier.vcdPath = vcdPath;
    result.verifier.timeoutSeconds = timeoutSeconds;
    return result;
}
