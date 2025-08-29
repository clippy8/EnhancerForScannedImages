/// \file threshold_utils.cpp
/// \brief Implementierung von Hilfsfunktionen für lokale Binarisierungen.
///
/// - apply_threshold: globaler Schwellwert
/// - make_integrals: Integralbilder für Mittelwerte und Varianzen
/// - box_stats: Statistik über beliebiges Fenster O(1)

#include "docenhancer/step5_binarization/threshold_utils.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace docenhancer {

    void apply_threshold(const std::vector<float>& in,
                         std::vector<float>& out,
                         float T)
    {
        out.resize(in.size());
    #ifdef DOCENHANCER_USE_OPENMP
    #pragma omp parallel for
    #endif
        for (ptrdiff_t i = 0; i < (ptrdiff_t)in.size(); ++i)
            out[(size_t)i] = (in[(size_t)i] > T) ? 255.f : 0.f;
    }


    Integrals make_integrals(const std::vector<float>& a, int w, int h){
        if (w<=0 || h<=0) throw std::runtime_error("make_integrals: bad size");
        if ((int)a.size()!=w*h) throw std::runtime_error("make_integrals: size mismatch");
        Integrals I; I.w=w; I.h=h;
        I.S.assign((size_t)(w+1)*(h+1), 0.0);
        I.Sq.assign((size_t)(w+1)*(h+1), 0.0);
        for (int y=1;y<=h;++y){
            double rows=0.0, rowsq=0.0;
            for (int x=1;x<=w;++x){
                double v = a[(y-1)*w + (x-1)];
                rows  += v;
                rowsq += v*v;
                size_t i = (size_t)y*(w+1) + x;
                I.S[i]  = I.S[i-(w+1)]  + rows;
                I.Sq[i] = I.Sq[i-(w+1)] + rowsq;
            }
        }
        return I;
    }

    void box_stats(const Integrals& I,
                   int x0, int y0, int x1, int y1,
                   double& mean, double& stddev)
    {
        x0 = std::clamp(x0, 0, I.w-1);
        y0 = std::clamp(y0, 0, I.h-1);
        x1 = std::clamp(x1, 0, I.w-1);
        y1 = std::clamp(y1, 0, I.h-1);

        int A = y0*(I.w+1) + x0;
        int B = y0*(I.w+1) + (x1+1);
        int C = (y1+1)*(I.w+1) + x0;
        int D = (y1+1)*(I.w+1) + (x1+1);

        double n = (x1-x0+1) * (y1-y0+1);
        double sum   = I.S[D]  - I.S[B]  - I.S[C]  + I.S[A];
        double sumsq = I.Sq[D] - I.Sq[B] - I.Sq[C] + I.Sq[A];

        mean = sum / n;
        double var = sumsq / n - mean*mean;
        if (var < 0) var = 0; // numerische Robustheit
        stddev = std::sqrt(var);
    }

} // namespace docenhancer
