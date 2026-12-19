#include "toydetector/detector.hpp"

#include <stdexcept>
#include <utility>

namespace td {

Detector::Detector(std::vector<Layer> layers, double b_field_tesla)
    : layers_(std::move(layers)), b_field_(b_field_tesla) {
    if (layers_.empty()) {
        throw std::invalid_argument("Detector: brak warstw");
    }
    if (b_field_ <= 0.0) {
        throw std::invalid_argument("Detector: pole B musi byc dodatnie");
    }
    double prev_radius = 0.0;
    for (const Layer& l : layers_) {
        if (l.radius <= prev_radius) {
            throw std::invalid_argument("Detector: promienie warstw musza rosnac i byc > 0");
        }
        if (l.half_length <= 0.0 || l.x_over_x0 < 0.0 || l.resolution < 0.0 ||
            l.efficiency < 0.0 || l.efficiency > 1.0) {
            throw std::invalid_argument("Detector: niefizyczne parametry warstwy");
        }
        prev_radius = l.radius;
    }
}

Detector Detector::makeDefault() {
    std::vector<Layer> layers;
    for (int i = 1; i <= 5; ++i) {
        Layer l;
        l.radius = 0.1 * i;
        layers.push_back(l);
    }
    return Detector(std::move(layers), 2.0);
}

}  // namespace td
