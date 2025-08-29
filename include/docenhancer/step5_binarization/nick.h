/// \file nick.h
/// \brief Schnittstelle für lokale NICK-Binarisierung.
///
/// Formel:
/// T = μ + k * sqrt( μ² + σ² )
/// mit gleitendem Fenster (ungerade Größe).
/// Typisch: k negativ (z. B. -0.2).
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief NICK-Binarisierung.
    ///
    /// \param in  Eingabebild (float, 0..255, Länge = w*h)
    /// \param out Ausgabebild (0/255 floats, Länge = w*h)
    /// \param w,h Bildabmessungen
    /// \param window Fenstergröße (ungerade, z. B. 31)
    /// \param k Parameter (typisch negativ, z. B. -0.2)
    /// \throws std::runtime_error bei ungültigen Parametern
    void nick(const std::vector<float>& in,
              std::vector<float>& out,
              int w, int h,
              int window,
              float k);

} // namespace docenhancer
