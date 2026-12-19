#pragma once
#include <vector>

namespace td {

/// Cylindryczna warstwa detektora (współosiowa z wiązką, oś z).
struct Layer {
    double radius = 0.0;          ///< promień [m]
    double half_length = 1.5;     ///< połowa długości wzdłuż z [m]
    double x_over_x0 = 0.01;      ///< grubość materiału w długościach radiacyjnych
    double resolution = 1.0e-4;   ///< rozdzielczość pozycji (sigma) [m]
    double efficiency = 0.98;     ///< prawdopodobieństwo zarejestrowania trafienia
};

/// Detektor: zestaw warstw w jednorodnym polu magnetycznym wzdłuż osi z.
class Detector {
public:
    /// Rzuca std::invalid_argument, gdy brak warstw, promienie nie rosną
    /// albo parametry są niefizyczne.
    Detector(std::vector<Layer> layers, double b_field_tesla);

    /// Domyślna geometria: 5 warstw (r = 0.1 ... 0.5 m), B = 2 T.
    static Detector makeDefault();

    const std::vector<Layer>& layers() const { return layers_; }
    double bField() const { return b_field_; }  ///< [T]

private:
    std::vector<Layer> layers_;
    double b_field_;
};

}  // namespace td
