/// \file nlm.cpp
/// \brief Non-Local-Means-Denoiser (einfache Referenzvariante).
///
/// Prinzip:
/// - Für jedes Pixel (x,y) werden Nachbarn in einem Suchfenster betrachtet.
/// - Ähnlichkeit = euklidische Distanz von Patch (Umgebung mit Radius r_p).
/// - Gewichtung: exp(-dist² / h²)
/// - Ausgabe: gewichtetes Mittel aller Kandidaten.
/// - Parallelisierung optional via OpenMP.
///
/// Hinweis: Diese Implementierung ist bewusst einfach und nicht hoch-optimiert.
/// Komplexität: O(w*h*search²*patch²)

#include "docenhancer/step1_denoise/nlm.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#ifdef DOCENHANCER_USE_OPENMP
#include <omp.h>
#endif

namespace docenhancer {

static inline int idx(int x,int y,int w){ return y*w + x; }
static inline float sq(float x){ return x*x; }

/// \brief Non-Local Means Denoising.
/// \param in Eingabebild (Graustufen 0..255, float)
/// \param out Ausgabebild (neu alloziert)
/// \param w,h Abmessungen
/// \param patchRadius Radius des Vergleichspatches (z. B. 2..4)
/// \param searchRadius Radius des Suchfensters (z. B. 8..12)
/// \param hparam Glättungsparameter h
/// \throws std::runtime_error bei ungültigen Eingaben
void nlm_denoise(const std::vector<float>& in, std::vector<float>& out,
                 int w, int h, int patchRadius, int searchRadius, float hparam)
{
    if (w <= 0 || h <= 0) throw std::runtime_error("nlm: bad size");
    if ((int)in.size() != w*h) throw std::runtime_error("nlm: size mismatch");
    if (patchRadius < 0 || searchRadius <= 0) throw std::runtime_error("nlm: bad radii");

    out.assign(w*h, 0.f);
    const float h2 = hparam*hparam;

    #ifdef DOCENHANCER_USE_OPENMP
    #pragma omp parallel for
    #endif
    for (int y=0; y<h; ++y){
        for (int x=0; x<w; ++x){
            float norm = 0.f;
            float sum  = 0.f;

            for (int dy=-searchRadius; dy<=searchRadius; ++dy){
                int yy = std::clamp(y+dy, 0, h-1);
                for (int dx=-searchRadius; dx<=searchRadius; ++dx){
                    int xx = std::clamp(x+dx, 0, w-1);

                    // Patch-Distanz
                    float dist2 = 0.f;
                    for (int py=-patchRadius; py<=patchRadius; ++py){
                        int y1 = std::clamp(y+py, 0, h-1);
                        int y2 = std::clamp(yy+py,0, h-1);
                        for (int px=-patchRadius; px<=patchRadius; ++px){
                            int x1 = std::clamp(x+px, 0, w-1);
                            int x2 = std::clamp(xx+px,0, w-1);
                            float d = in[idx(x1,y1,w)] - in[idx(x2,y2,w)];
                            dist2 += d*d;
                        }
                    }

                    float wgt = std::exp(-dist2 / (h2));
                    norm += wgt;
                    sum  += wgt * in[idx(xx,yy,w)];
                }
            }
            out[idx(x,y,w)] = (norm > 0.f) ? (sum / norm) : in[idx(x,y,w)];
        }
    }
}

} // namespace docenhancer
