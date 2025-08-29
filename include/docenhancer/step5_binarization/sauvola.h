/// \file sauvola.h
/// \brief Schnittstelle für lokale Sauvola-Binarisierung.
///
/// Formel:
/// T(x,y) = μ(x,y) * ( 1 + k * (σ(x,y)/R - 1) )
/// mit gleitendem Fenster (ungerade Größe).
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief Sauvola-Binarisierung.
    ///
    /// \param in  Eingabebild (float, 0..255, Länge = w*h)
    /// \param out Ausgabebild (0/255 floats, Länge = w*h)
    /// \param w,h Bildabmessungen
    /// \param window Fenstergröße (ungerade, z. B. 31)
    /// \param k Empirischer Parameter (typ. 0.2..0.5)
    /// \param R Dynamikbereich (typ. 128)
    /// \throws std::runtime_error bei ungültigen Parametern
    void sauvola(const std::vector<float>& in,
                 std::vector<float>& out,
                 int w, int h,
                 int window,
                 float k,
                 float R);

} // namespace docenhancer
