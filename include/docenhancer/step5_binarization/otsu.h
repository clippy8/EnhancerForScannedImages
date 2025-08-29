/// \file otsu.h
/// \brief Schnittstelle für globale Otsu-Binarisierung.
///
/// Liefert den globalen Schwellwert T (0..255), der die Between-Class-Varianz maximiert.
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief Berechnet den Otsu-Schwellenwert für ein Graustufenbild.
    ///
    /// \param gray Graustufenbild (float, Werte 0..255, Länge = w*h)
    /// \return globaler Schwellwert T (0..255)
    float otsu_threshold(const std::vector<float>& gray);

} // namespace docenhancer
