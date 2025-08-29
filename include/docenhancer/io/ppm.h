/// \file ppm.h
/// \brief Schnittstelle für PPM-I/O (Format P6, 8/16 Bit).
///
/// Lese/Schreibe PPM (P6, binär). 16-Bit-Eingaben (big-endian) werden auf
/// 8-Bit skaliert. Kommentare im Header werden toleriert.
#pragma once
#include <string>
#include "docenhancer/io/image.h"   // stellt ImageRGB bereit

namespace docenhancer {

    /// \brief Metadaten eines PPM-Bildes.
    struct PpmInfo { int width{0}, height{0}, maxval{255}; };

    /// \brief Lese PPM (P6). Unterstützt 8-Bit und 16-Bit (big-endian -> 8-Bit Skala).
    /// \param path Dateipfad
    /// \param info Optionaler Rückgabecontainer für Breite/Höhe/maxval
    /// \throws std::runtime_error bei I/O-Fehlern, ungültigem Header oder unerwartetem EOF.
    ImageRGB read_ppm(const std::string& path, PpmInfo* info = nullptr);

    /// \brief Schreibe PPM (P6, maxval=255).
    /// \throws std::runtime_error bei ungültigem Bild oder Schreibfehlern.
    void     write_ppm(const std::string& path, const ImageRGB& img);

} // namespace docenhancer
