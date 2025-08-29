/// \file image.h
/// \brief Grundlegende Bildstrukturen und Konvertierungen Graustufe <-> RGB.
///
/// Enthält die Kernstruktur `ImageRGB` (8-Bit RGB) sowie Hilfsfunktionen zur
/// Konvertierung in Gleitkomma-Graustufen (0..255) und zurück.
#pragma once
#include <cstdint>
#include <vector>
#include <cmath>
#include <algorithm>
#include <stdexcept>

namespace docenhancer {

    /// \brief Container für 8-Bit-RGB-Bilder.
    ///
    /// - Datenlayout: interleaved **RGBRGB...**
    /// - Invariante: `data.size() == width * height * 3`
    struct ImageRGB {
        int width{0};   ///< Bildbreite in Pixeln
        int height{0};  ///< Bildhöhe in Pixeln
        std::vector<uint8_t> data; ///< Pixel-Daten (interleaved)
        /// \brief Prüft, ob width/height > 0 und die Datengröße konsistent ist.
        bool valid() const {
            return width>0 && height>0 &&
                   data.size() == (size_t)width*height*3;
        }
    };

    /// \brief RGB -> Graustufen (Gleitkomma 0..255).
    ///
    /// Verwendet Rec.709-Gewichte (0.2126, 0.7152, 0.0722) auf 8-Bit-Kanälen.
    /// \throws std::runtime_error wenn das Eingabebild ungültig ist.
    std::vector<float> to_grayscale(const ImageRGB& rgb);

    /// \brief Graustufen (0..255) -> RGB (alle drei Kanäle identisch).
    ///
    /// \param gray Luminanzwerte 0..255 (w*h Elemente)
    /// \param w,h  Zielabmessungen
    /// \throws std::runtime_error bei ungültigen Abmessungen oder Größenfehlern.
    ImageRGB grayscale_to_rgb(const std::vector<float>& gray, int w, int h);

} // namespace docenhancer
