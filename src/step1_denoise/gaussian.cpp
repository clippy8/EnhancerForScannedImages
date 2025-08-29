/// \file gaussian.cpp
/// \brief Gaußsches Weichzeichnen (Denoising, separabel).
///
/// Implementiert ein separables Gauß-Filter (erst horizontal, dann vertikal).
/// - Filterradius = ceil(3 * sigma)
/// - Gewichte werden normalisiert
/// - Randbehandlung: Clamp (Randpixel replizieren)
/// - Parallelisierung optional via OpenMP

#include "docenhancer/step1_denoise/gaussian.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
static void box_blur_1d(const std::vector<float>& in,
                        std::vector<float>& out,
                        int w, int h, int r, bool horizontal)
{
    out.assign(in.size(), 0.f);
    if (horizontal) {
        // pro Zeile gleitendes Fenster
#ifdef _OPENMP
#pragma omp parallel for
#endif
        for (int y=0; y<h; ++y) {
            float sum = 0.f;
            // Startfenster
            for (int i=-r; i<=r; ++i) {
                int xx = std::clamp(i, 0, w-1);
                sum += in[y*w + xx];
            }
            out[y*w + 0] = sum;
            for (int x=1; x<w; ++x) {
                int add = std::min(x+r, w-1);
                int rem = std::max(x-r-1, 0);
                sum += in[y*w + add] - in[y*w + rem];
                out[y*w + x] = sum;
            }
        }
    } else {
        // pro Spalte gleitendes Fenster
#ifdef _OPENMP
#pragma omp parallel for
#endif
        for (int x=0; x<w; ++x) {
            float sum = 0.f;
            for (int i=-r; i<=r; ++i) {
                int yy = std::clamp(i, 0, h-1);
                sum += in[yy*w + x];
            }
            out[0*w + x] = sum;
            for (int y=1; y<h; ++y) {
                int add = std::min(y+r, h-1);
                int rem = std::max(y-r-1, 0);
                sum += in[add*w + x] - in[rem*w + x];
                out[y*w + x] = sum;
            }
        }
    }
}

#ifdef DOCENHANCER_USE_OPENMP
#include <omp.h>
#endif

namespace docenhancer {

    /// \brief Erzeuge 1D-Gauß-Kernel für gegebenes Sigma.
    /// \param sigma Standardabweichung (>0)
    /// \return Normalisierter Vektor der Länge (2*r+1), r≈3*sigma
    static std::vector<float> kernel_1d(float sigma) {
        int r = std::max(1, (int)std::ceil(3.f*sigma));
        int n = 2*r + 1;
        std::vector<float> k(n);
        float s2 = 2.f * sigma * sigma, sum = 0.f;
        for (int i=-r; i<=r; ++i) {
            float v = std::exp(-(i*i)/s2);
            k[i+r] = v;
            sum += v;
        }
        for (auto &v : k) v /= sum;
        return k;
    }

    /// \brief Gauß-Filter auf Graustufenbild anwenden.
    ///
    /// \param in  Eingabebild (float, 0..255, Größe w*h)
    /// \param out Ausgabebild (wird neu alloziert)
    /// \param w,h Bildabmessungen
    /// \param sigma Standardabweichung des Gauß-Filters
    /// \throws std::runtime_error bei ungültigen Parametern
    void gaussian_blur(const std::vector<float>& in, std::vector<float>& out, int w, int h, float sigma) {
#ifdef DOCENHANCER_FAST_GAUSS
        // Approximation: 3x Box-Blur, Radius ~ sigma*sqrt(3/π)
        if (sigma >= 10.0f) { // nur für große sigma lohnend
            int r = std::max(1, (int)std::round(sigma * 1.0f));
            std::vector<float> tmp1, tmp2, tmp3;

            // drei hintereinander geschaltete Box-Filter
            box_blur_1d(in, tmp1, w, h, r, true);
            box_blur_1d(tmp1, tmp2, w, h, r, false);
            box_blur_1d(tmp2, tmp3, w, h, r, true);
            box_blur_1d(tmp3, out, w, h, r, false);

            // normieren
            float norm = 1.f / ((2*r+1)*(2*r+1));
    #ifdef _OPENMP
    #pragma omp parallel for
    #endif
            for (ptrdiff_t i=0; i<(ptrdiff_t)out.size(); ++i)
                out[i] *= norm*norm; // 2D Normierung
            return;
        }
#endif

        if (w <= 0 || h <= 0) throw std::runtime_error("gaussian_blur: bad size");
        if ((int)in.size() != w*h) throw std::runtime_error("gaussian_blur: size mismatch");
        if (sigma <= 0.f) { out = in; return; }

        auto k = kernel_1d(sigma);
        int r = (int)k.size()/2;

        std::vector<float> tmp(w*h, 0.f);
        out.assign(w*h, 0.f);

        // horizontal
#ifdef DOCENHANCER_USE_OPENMP
#pragma omp parallel for
#endif
        for (int y=0; y<h; ++y){
            for (int x=0; x<w; ++x){
                float s = 0.f;
                for (int i=-r; i<=r; ++i){
                    int xx = std::clamp(x+i, 0, w-1);
                    s += in[y*w + xx] * k[i+r];
                }
                tmp[y*w + x] = s;
            }
        }

        // vertical
#ifdef DOCENHANCER_USE_OPENMP
#pragma omp parallel for
#endif
        for (int y=0; y<h; ++y){
            for (int x=0; x<w; ++x){
                float s = 0.f;
                for (int i=-r; i<=r; ++i){
                    int yy = std::clamp(y+i, 0, h-1);
                    s += tmp[yy*w + x] * k[i+r];
                }
                out[y*w + x] = s;
            }
        }
    }

} // namespace docenhancer
