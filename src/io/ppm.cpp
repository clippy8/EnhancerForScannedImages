/// \file ppm.cpp
/// \brief PPM-I/O (Format P6, 8/16 Bit) mit robustem Header-Parsing.
///
/// Unterstützt:
///  - P6 (binär), Kommentare im Header
///  - 8-Bit und 16-Bit Big-Endian (Skalierung auf 8-Bit)
///  - tolerantes Trennen von Header und Pixeldaten
#include "docenhancer/io/ppm.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <cctype>
#include <stdexcept>
#include <algorithm>

namespace docenhancer {

/// \brief Tokenizer für PPM-Header (überspringt Whitespace & Kommentare).
/// \return Nächstes Token aus dem Stream.
static std::string next_token(std::istream& in) {
    std::string tok; char c;
    // skip whitespace/comments
    while (in.get(c)) {
        if (std::isspace(static_cast<unsigned char>(c))) continue;
        if (c == '#') { std::string dummy; std::getline(in, dummy); continue; }
        tok.push_back(c); break;
    }
    while (in.get(c)) {
        if (std::isspace(static_cast<unsigned char>(c))) break;
        tok.push_back(c);
    }
    return tok;
}

/// \brief Lese PPM (P6). 16-Bit Big-Endian wird auf 8-Bit herunterskaliert.
/// \throws std::runtime_error bei Dateifehlern, ungültigem Header oder unerwartetem EOF.
ImageRGB read_ppm(const std::string& path, PpmInfo* info) {
    std::ifstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("read_ppm: cannot open " + path);
    f.clear();
    f.seekg(0, std::ios::beg); // optional, schadet nicht

    // --- Robust: erst 2 Bytes direkt lesen, sonst Fallback auf tokenizer ---
    std::streampos start = f.tellg();
    char m0 = 0, m1 = 0;
    if (!f.get(m0) || !f.get(m1)) {
        throw std::runtime_error("read_ppm: only P6 supported");
    }
    if (!(m0=='P' && m1=='6')) {
        // Fallback: einige Dateien beginnen (unerlaubt) mit WS/Kommentar
        f.clear();
        f.seekg(start);
        const auto magic = next_token(f);
        if (magic != "P6") throw std::runtime_error("read_ppm: only P6 supported");
    }

    const int w = std::stoi(next_token(f));
    const int h = std::stoi(next_token(f));
    const int maxv = std::stoi(next_token(f));
    if (w <= 0 || h <= 0)   throw std::runtime_error("read_ppm: bad dimensions");
    if (maxv <= 0 || maxv > 65535) throw std::runtime_error("read_ppm: bad maxval");

    // Header/Data-Trennung robust handhaben
    {
        int c = f.peek();
        if (c == EOF) throw std::runtime_error("read_ppm: unexpected EOF after header");
        char ch; f.get(ch);
        if (!std::isspace(static_cast<unsigned char>(ch))) f.unget();
    }

    const bool two_bytes = (maxv > 255);
    const size_t samples = static_cast<size_t>(w) * static_cast<size_t>(h) * 3;
    ImageRGB img; img.width = w; img.height = h; img.data.resize(samples);

    if (!two_bytes) {
        f.read(reinterpret_cast<char*>(img.data.data()),
               static_cast<std::streamsize>(samples));
        if (!f) throw std::runtime_error("read_ppm: unexpected EOF in 8-bit pixel data");
        if (info) { info->width = w; info->height = h; info->maxval = maxv; }
        return img;
    }

    // 16-bit big-endian -> 8-bit skalieren
    const size_t bytes = samples * 2;
    std::vector<unsigned char> raw(bytes);
    f.read(reinterpret_cast<char*>(raw.data()), static_cast<std::streamsize>(bytes));
    if (!f) throw std::runtime_error("read_ppm: unexpected EOF in 16-bit pixel data");

    for (size_t i = 0, j = 0; i < samples; ++i, j += 2) {
        const unsigned int hi = raw[j];
        const unsigned int lo = raw[j+1];
        const unsigned int val16 = (hi << 8) | lo;
        const float scaled = 255.0f * (static_cast<float>(val16) / static_cast<float>(maxv));
        img.data[i] = static_cast<unsigned char>(std::lround(std::clamp(scaled, 0.0f, 255.0f)));
    }
    if (info) { info->width = w; info->height = h; info->maxval = maxv; }
    return img;
}

/// \brief Schreibe PPM (P6, maxval=255).
/// \throws std::runtime_error wenn Bild ungültig oder Schreibfehler auftreten.
void write_ppm(const std::string& path, const ImageRGB& img) {
    if (!img.valid()) throw std::runtime_error("write_ppm: invalid image");
    std::ofstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("write_ppm: cannot open for write: " + path);
    // ein Header-Write + ein großer Data-Write (wenig Systemcalls; SSD-freundlich).
    f << "P6\n" << img.width << ' ' << img.height << "\n255\n";
    f.write(reinterpret_cast<const char*>(img.data.data()),
            static_cast<std::streamsize>(img.data.size()));
    if (!f) throw std::runtime_error("write_ppm: write error");
}

} // namespace docenhancer
