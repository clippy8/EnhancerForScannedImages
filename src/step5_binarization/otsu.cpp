/// \file otsu.cpp
/// \brief Otsu-Schwellenwert (global) mit thread-privaten Histogrammen.
///
/// Idee:
///   Wähle T, der die Varianz zwischen Vorder- und Hintergrund maximiert.
/// Komplexität:
///   O(256 + N) ≈ O(N).
/// Performance-Note:
///   Histogramm-Aufbau ist bandbreitenlimitiert. Wir vermeiden Atomics,
///   indem jeder Thread ein privates 256-Bin-Histogramm füllt und wir
///   anschließend einmal reduzieren. Das skaliert deutlich besser als
///   ein globales Histogramm mit Atomics.
///
/// Schnittstelle:
///   Unverändert zur alten Version (float 0..255 in, float T 0..255 out).

#include "docenhancer/step5_binarization/otsu.h"
#include <algorithm>
#include <cstdint>
#include <cmath>
#include <stdexcept>
#include <vector>

#ifdef DOCENHANCER_USE_OPENMP
  #include <omp.h>
#endif

namespace docenhancer {

    /// \brief Schnelles Clamping auf 0..255 für int.
    static inline int clamp255_i(int v){
        return (v < 0) ? 0 : (v > 255 ? 255 : v);
    }

    /// \brief Berechne Otsu-Schwelle (0..255) für float-Graubild (0..255).
    float otsu_threshold(const std::vector<float>& in)
    {
        const int N = (int)in.size();
        if (N == 0) return 0.f; // wie bisher: leer -> 0

        // ---- (1) Histogramm (256 Bins) ----
        // Thread-privat sammeln, danach Reduktion.
        // Typ uint32_t reicht: N <= 4e9.
        uint32_t hist[256];
        std::fill(std::begin(hist), std::end(hist), 0u);

    #ifdef DOCENHANCER_USE_OPENMP
        const int T = std::max(1, omp_get_max_threads());
        std::vector<uint32_t> H((size_t)T * 256u, 0u);

        #pragma omp parallel
        {
            const int tid = omp_get_thread_num();
            uint32_t* __restrict hloc = H.data() + (size_t)tid * 256u;

            // statische Verteilung: gute Cache-Lokalität beim linearen Durchlauf
            #pragma omp for schedule(static)
            for (ptrdiff_t i = 0; i < (ptrdiff_t)N; ++i) {
                // schnell statt std::lround(): rundet zur nächsten Ganzzahl
                // (entspricht ungefähr lround() für 0..255)
                int b = clamp255_i((int)(in[(size_t)i] + 0.5f));
                hloc[b] += 1u;
            }
        }

        // Reduktion (Summe über Threads) -> globales hist[256]
        for (int b = 0; b < 256; ++b) {
            uint32_t s = 0;
            for (int t = 0; t < T; ++t) s += H[(size_t)t * 256u + (size_t)b];
            hist[b] = s;
        }
    #else
        // Single-Thread-Fallback
        for (size_t i = 0; i < (size_t)N; ++i) {
            int b = clamp255_i((int)(in[i] + 0.5f));
            hist[b] += 1u;
        }
    #endif

        // ---- (2) Otsu: Between-Class-Varianz maximieren ----
        // total_sum = Summe aller Grauwerte (t * hist[t])
        uint64_t total_sum = 0;
        for (int t = 0; t < 256; ++t)
            total_sum += (uint64_t)t * (uint64_t)hist[t];

        uint32_t wB = 0;       // Gewicht Klasse "Background" (<= T)
        uint64_t sumB = 0;     // Summe Grauwerte in Background-Klasse
        double varMax = -1.0;  // beste Between-Class-Varianz
        int threshold = 0;     // bestes T

        for (int t = 0; t < 256; ++t) {
            wB += hist[t];
            if (wB == 0) continue;

            uint32_t wF = (uint32_t)N - wB; // Gewicht "Foreground" (> T)
            if (wF == 0) break;

            sumB += (uint64_t)t * (uint64_t)hist[t];

            const double mB = (double)sumB / (double)wB;
            const double mF = (double)(total_sum - sumB) / (double)wF;

            const double diff = mB - mF;
            const double between = (double)wB * (double)wF * diff * diff;

            if (between > varMax) {
                varMax = between;
                threshold = t;
            }
        }

        return (float)threshold; // 0..255
    }

} // namespace docenhancer
