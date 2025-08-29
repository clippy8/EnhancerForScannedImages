/// \file threshold_utils.h
/// \brief Hilfsfunktionen für lokale Binarisierungen (Integralbilder, Threshold-Anwendung).
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief Wende einen festen Schwellwert T auf alle Pixel an.
    /// out[i] = (in[i] > T) ? 255 : 0
    void apply_threshold(const std::vector<float>& in,
                         std::vector<float>& out,
                         float T);

    /// \brief Struktur für Integralbilder (Summe und Quadratsumme).
    struct Integrals {
        std::vector<double> S;  ///< Integral der Werte
        std::vector<double> Sq; ///< Integral der Quadrate
        int w{0}, h{0};
    };

    /// \brief Erzeuge Integralbilder (S, Sq).
    /// Größe = (w+1) * (h+1).
    /// \throws std::runtime_error bei Größenfehlern
    Integrals make_integrals(const std::vector<float>& a, int w, int h);

    /// \brief Berechne Mittelwert und Standardabweichung im Fenster [x0..x1]×[y0..y1].
    /// Indizes werden auf Bildgrenzen geclamped.
    void box_stats(const Integrals& I,
                   int x0, int y0, int x1, int y1,
                   double& mean, double& stddev);

} // namespace docenhancer
