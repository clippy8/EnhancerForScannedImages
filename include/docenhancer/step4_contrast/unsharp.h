/// \file unsharp.h
/// \brief Schnittstelle für Unsharp Masking (Kontrastverstärkung).
///
/// Idee: Erhöhe die lokalen Kanten durch Verstärkung der Differenz
/// zwischen Bild und geglätteter Version.
/// - Formel: out = clamp( in + amount * (in - gauss(in, sigma)) )
/// - Typische Parameter: sigma ≈ 0.8..1.5, amount ≈ 0.5..1.5
#pragma once
#include <vector>

namespace docenhancer {

    /// \brief Unsharp Mask anwenden.
    ///
    /// \param in  Eingabebild (Graustufen 0..255, float, Länge = w*h)
    /// \param out Ausgabebild (neu alloziert)
    /// \param w,h Bildabmessungen
    /// \param sigma Gauß-Sigma für die Glättung
    /// \param amount Verstärkungsfaktor für den Hochpass-Anteil
    /// \throws std::runtime_error bei ungültigen Eingaben
    void unsharp_mask(const std::vector<float>& in,
                      std::vector<float>& out,
                      int w, int h,
                      float sigma,
                      float amount);

} // namespace docenhancer
