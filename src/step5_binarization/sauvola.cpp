/// \file sauvola.cpp
/// \brief Implementierung der Sauvola-Binarisierung (lokal, adaptiv).
///
/// Idee: Lokale Schwelle T(x,y) basiert auf gleitendem Mittelwert und Standardabweichung.
/// Integralbilder ermöglichen O(1) pro Pixel.

#include "docenhancer/step5_binarization/sauvola.h"
#include "docenhancer/step5_binarization/threshold_utils.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#ifdef DOCENHANCER_USE_OPENMP
#include <omp.h>
#endif

namespace docenhancer {

    static inline int idx(int x,int y,int w){ return y*w + x; }

    void sauvola(const std::vector<float>& in,
                 std::vector<float>& out,
                 int w, int h,
                 int window,
                 float k,
                 float R)
    {
        if (w<=0 || h<=0) throw std::runtime_error("sauvola: bad size");
        if ((int)in.size()!=w*h) throw std::runtime_error("sauvola: size mismatch");
        if (window < 3) window = 3;
        if ((window & 1) == 0) window += 1; // ungerade erzwingen

        Integrals I = make_integrals(in, w, h);
        int r = window/2;

        out.assign(w*h, 0.f);

#ifdef DOCENHANCER_USE_OPENMP
#pragma omp parallel for
#endif
        for (int y=0; y<h; ++y){
            for (int x=0; x<w; ++x){
                double mean, sd; box_stats(I, x-r, y-r, x+r, y+r, mean, sd);
                double T = mean * (1.0 + k * (sd / R - 1.0));
                out[idx(x,y,w)] = (in[idx(x,y,w)] > T) ? 255.f : 0.f;
            }
        }
    }

} // namespace docenhancer
