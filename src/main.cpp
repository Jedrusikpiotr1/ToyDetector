#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "toydetector/detector.hpp"
#include "toydetector/generator.hpp"
#include "toydetector/version.hpp"

int main() {
    std::cout << "ToyDetector v" << td::version() << "\n\n";

    const td::Detector det = td::Detector::makeDefault();
    std::cout << "Detektor: " << det.layers().size() << " warstw, B = " << det.bField()
              << " T, promienie [m]:";
    for (const auto& l : det.layers()) {
        std::cout << ' ' << l.radius;
    }
    std::cout << "\n\n";

    td::ParticleGenerator gen;  // domyslna konfiguracja, ziarno 12345
    const td::GeneratorConfig& cfg = gen.config();

    const int n_events = 20000;
    const int n_bins = 19;
    const double bin_w = (cfg.pt_max - cfg.pt_min) / n_bins;
    std::vector<int> bins(n_bins, 0);
    for (int i = 0; i < n_events; ++i) {
        const td::Particle p = gen.generate();
        const int b = std::min(n_bins - 1, static_cast<int>((p.pt() - cfg.pt_min) / bin_w));
        ++bins[b];
    }

    std::cout << "Rozklad pT (" << n_events << " czastek):\n";
    const int max_count = *std::max_element(bins.begin(), bins.end());
    for (int b = 0; b < n_bins; ++b) {
        const double lo = cfg.pt_min + b * bin_w;
        std::cout << lo << "-" << lo + bin_w << " GeV/c | "
                  << std::string(static_cast<std::size_t>(40.0 * bins[b] / max_count), '#') << ' '
                  << bins[b] << '\n';
    }
    return 0;
}
