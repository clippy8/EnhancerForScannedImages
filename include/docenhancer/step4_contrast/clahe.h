/// \file clahe.h
/// \brief Schnittstelle für CLAHE (Contrast Limited Adaptive Histogram Equalization).
///
/// Prinzip:
/// - Bild wird in Kacheln (tile_w × tile_h) aufgeteilt.
/// - Für jede Kachel: Histogramm berechnen, Cliplimit anwenden,
///   CDF → Mapping.
/// - Pixel werden per bilinearer Interpolation der Nachbar-Kacheln
///   gemappt.
/// - nbins=256 für 8-Bit.
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief Contrast Limited Adaptive Histogram Equalization.
    ///
    /// \param in  Eingabebild (Graustufen 0..255, float, Länge = w*h)
    /// \param out Ausgabebild (neu alloziert)
    /// \param w,h Bildabmessungen
    /// \param tile_w, tile_h Kachelgröße
    /// \param clip_factor Faktor für Histogramm-Clipping
    /// \param nbins Anzahl Histogrammbins (default 256)
    /// \throws std::runtime_error bei ungültigen Parametern
    void clahe(const std::vector<float>& in,
               std::vector<float>& out,
               int w, int h,
               int tile_w, int tile_h,
               float clip_factor = 2.0f,
               int nbins = 256);

} // namespace docenhancer
