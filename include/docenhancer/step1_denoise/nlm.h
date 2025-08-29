/// \file nlm.h
/// \brief Schnittstelle für Non-Local Means Denoising (NLM).
///
/// Referenzimplementierung von NLM:
/// - Für jedes Pixel werden Nachbarn in einem Suchfenster betrachtet.
/// - Gewichtung basiert auf Patch-Ähnlichkeit.
/// - Ausgabewert ist gewichtetes Mittel.
/// Komplexität: O(w*h*search²*patch²), daher primär für Qualitätstests geeignet.
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief Non-Local Means Denoising.
    ///
    /// \param in  Eingabebild (Graustufen, float, Länge = w*h)
    /// \param out Ausgabebild (wird alloziert und beschrieben)
    /// \param w,h Bildabmessungen
    /// \param patchRadius Radius des Vergleichspatches (typ. 2..4)
    /// \param searchRadius Radius des Suchfensters (typ. 8..12)
    /// \param h_strength Glättungsparameter h (je größer, desto stärker)
    /// \throws std::runtime_error bei ungültigen Parametern
    void nlm_denoise(const std::vector<float>& in,
                     std::vector<float>& out,
                     int w, int h,
                     int patchRadius,
                     int searchRadius,
                     float h_strength);

} // namespace docenhancer
