/// \file gaussian.h
/// \brief Schnittstelle für Gaußsches Weichzeichnen (Denoising).
///
/// Implementiert einen separablen Gauß-Filter (erst horizontal, dann vertikal).
/// - Eingabe: Graustufenbild (float 0..255, Größe w*h)
/// - Ausgabe: geglättetes Bild gleicher Größe
/// - Sigma > 0: Weichzeichnung; Sigma <= 0: Eingabe wird kopiert
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief Gauß-Filter anwenden.
    ///
    /// \param in  Eingabebild (Graustufen, float, Länge = w*h)
    /// \param out Ausgabebild (wird alloziert und beschrieben)
    /// \param w,h Bildabmessungen
    /// \param sigma Standardabweichung des Gauß-Kerns (>0)
    /// \throws std::runtime_error bei ungültigen Eingaben
    void gaussian_blur(const std::vector<float>& in,
                       std::vector<float>& out,
                       int w, int h,
                       float sigma);

} // namespace docenhancer
