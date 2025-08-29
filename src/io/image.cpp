/// \file image.cpp
/// \brief Implementierung der Grundkonvertierungen RGB <-> Graustufen.
#include "docenhancer/io/image.h"
// (Indirekt genutzt:) std::lround kommt via <cmath> aus dem Header rein.

namespace docenhancer {

    /// \brief Clamping von Float auf 0..255 mit Rundung.
    static inline uint8_t sat_u8(float x){
        if (x < 0.f)   return 0;
        if (x > 255.f) return 255;
        return static_cast<uint8_t>(std::lround(x));
    }

    /// \brief RGB -> Graustufen (0..255, float).
    /// \details Linear auf 8-Bit-Kanälen mit Rec.709-Gewichten:
    ///          Y = 0.2126 R + 0.7152 G + 0.0722 B.
    /// \throws std::runtime_error bei ungültigem Eingabebild.
    std::vector<float> to_grayscale(const ImageRGB& rgb){
        if (!rgb.valid()) throw std::runtime_error("to_grayscale: invalid image");
        std::vector<float> g(rgb.width*rgb.height);
        for (int i=0;i<rgb.width*rgb.height;++i){
            float r=rgb.data[3*i+0], gg=rgb.data[3*i+1], b=rgb.data[3*i+2];
            g[i]=0.2126f*r + 0.7152f*gg + 0.0722f*b;
        }
        return g;
    }

    /// \brief Graustufen -> RGB, Kanäle identisch (clamping auf 0..255).
    /// \throws std::runtime_error bei w/h <= 0 oder Größenmismatch.
    ImageRGB grayscale_to_rgb(const std::vector<float>& gray, int w, int h){
        if (w<=0||h<=0) throw std::runtime_error("grayscale_to_rgb: bad size");
        if ((int)gray.size()!=w*h) throw std::runtime_error("grayscale_to_rgb: size mismatch");
        ImageRGB out; out.width=w; out.height=h; out.data.resize((size_t)w*h*3);
        for (int i=0;i<w*h;++i){
            uint8_t v=sat_u8(gray[i]);
            out.data[3*i+0]=v; out.data[3*i+1]=v; out.data[3*i+2]=v;
        }
        return out;
    }

} // namespace docenhancer
