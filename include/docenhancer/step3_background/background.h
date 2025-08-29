/// \file background.h
/// \brief Hintergrund-Normalisierung (Subtract, Divide, Edge-aware Divide).
///
/// Ziel: Entfernung langsamer Beleuchtungsschwankungen / Shading.
/// Implementiert drei Varianten:
/// - Subtract: Subtraktion des geglätteten Hintergrunds + Offset
/// - Divide:   Division durch geglätteten Hintergrund * Target
/// - Divide edge-aware: wie Divide, aber unterdrückt Text in der
///   Hintergrundschätzung (Maskierung + Integralbilder)
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief Hintergrund-Subtraktion.
    ///
    /// \param in Eingabebild (float, 0..255, Länge = w*h)
    /// \param out Ausgabebild (neu alloziert)
    /// \param w,h Bildabmessungen
    /// \param sigma Standardabweichung des Gauß-Kernels für Hintergrund
    /// \param offset additiver Offset (z. B. 128), um Werte im 0..255-Bereich zu halten
    void background_subtract(const std::vector<float>& in,
                             std::vector<float>& out,
                             int w, int h,
                             float sigma, float offset);

    /// \brief Hintergrund-Division.
    ///
    /// \param sigma Gauß-Sigma für Hintergrund
    /// \param target Zielhelligkeit nach Division (z. B. 180..200)
    /// \param eps kleiner Wert zum Schutz vor Division durch 0
    void background_divide(const std::vector<float>& in,
                           std::vector<float>& out,
                           int w, int h,
                           float sigma, float target, float eps);

    /// \brief Edge-aware Hintergrund-Division.
    ///
    /// Idee: Textbereiche per Otsu-Maske ausblenden, dann lokale Mittelwerte
    /// über Nicht-Text berechnen (Integralbilder). Vermeidet Halos an Textkanten.
    ///
    /// \param radius Fensterhalbgröße (Fenster ≈ 2*radius+1)
    /// \param target Zielhelligkeit
    /// \param eps kleiner Wert zum Schutz vor Division durch 0
    void background_divide_edgeaware(const std::vector<float>& in,
                                     std::vector<float>& out,
                                     int w, int h,
                                     int radius, float target, float eps);

} // namespace docenhancer
