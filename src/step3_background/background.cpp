/// \file background.cpp
/// \brief Implementierung der Hintergrund-Normalisierung.
///
/// Varianten:
/// - Subtract: Subtraktion geglätteter Hintergrund + Offset
/// - Divide: Division durch geglätteten Hintergrund * Target
/// - Divide edge-aware: maskierte Mittelwerte (Text ausblenden per Otsu, Integralbilder)

#include "docenhancer/step3_background/background.h"
#include "docenhancer/step1_denoise/gaussian.h"
#include <algorithm>
#include <cmath>
#include <cstdint>  // uint8_t

#ifdef _OPENMP
#include <omp.h>
#endif


namespace docenhancer {

/// \brief Clamping auf [0,255].
static inline float clamp255(float x){
    return std::max(0.f, std::min(255.f, x));
}

// ------------------- Subtract -------------------

/// \brief Hintergrund-Subtraktion: out = in - bg + offset
void background_subtract(const std::vector<float>& in,
                         std::vector<float>& out,
                         int w, int h,
                         float sigma, float offset)
{
    std::vector<float> bg;
    gaussian_blur(in, bg, w, h, sigma);
    out.resize(in.size());
    #ifdef _OPENMP
    #pragma omp parallel for
    #endif
    for (ptrdiff_t i=0; i<(ptrdiff_t)in.size(); ++i)
        out[i] = clamp255(in[i] - bg[i] + offset);

}

// -------------------- Divide --------------------

/// \brief Hintergrund-Division: out = target * in / bg
/// bg berechnet mit Gauß-Glättung (sigma).
void background_divide(const std::vector<float>& in,
                       std::vector<float>& out,
                       int w, int h,
                       float sigma, float target, float eps)
{
    std::vector<float> bg;
    gaussian_blur(in, bg, w, h, sigma);
    out.resize(in.size());
    #ifdef _OPENMP
    #pragma omp parallel for
    #endif
    for (ptrdiff_t i=0; i<(ptrdiff_t)in.size(); ++i){
        float b = std::max(bg[i], eps);
        out[i] = clamp255(target * in[i] / b);
    }

}

// -------- Edge-aware Divide (maskierte Mittel) --------

/// \brief 3x3-Dilatation einer Binärmaske.
static void dilate3x3(std::vector<uint8_t>& m, int w, int h){
    auto src = m;
    auto idx = [w](int x,int y){ return y*w + x; };
    for (int y=0;y<h;++y){
        for (int x=0;x<w;++x){
            uint8_t v=0;
            for (int j=-1;j<=1;++j)
                for (int i=-1;i<=1;++i){
                    int xx = std::clamp(x+i,0,w-1);
                    int yy = std::clamp(y+j,0,h-1);
                    v = std::max(v, src[idx(xx,yy)]);
                }
            m[idx(x,y)] = v;
        }
    }
}

/// \brief Edge-aware Hintergrund-Division.
/// - Schritt 1: Textmaske via Otsu-Schwelle, dilatiert.
/// - Schritt 2: Integralbilder über Nicht-Text → lokale Mittelwerte.
/// - Schritt 3: Divide mit Zielhelligkeit target.
/// Vorteil: reduziert Halos an Textkanten.
void background_divide_edgeaware(const std::vector<float>& in,
                                 std::vector<float>& out,
                                 int w, int h,
                                 int radius, float target, float eps)
{
    // 1) Grobe Textmaske per Otsu
    double hist[256]{};
    for (float v: in){
        int b = std::clamp((int)std::lround(v), 0, 255);
        hist[b] += 1.0;
    }
    int N = w*h; double sum=0;
    for(int t=0;t<256;++t) sum += t*hist[t];
    double sumB=0; int wB=0; double varMax=0; int thr=0;
    for(int t=0;t<256;++t){
        wB += (int)hist[t]; if (!wB) continue;
        int wF = N - wB; if (!wF) break;
        sumB += t*hist[t];
        double mB=sumB/wB, mF=(sum-sumB)/wF;
        double vb=(double)wB*wF*(mB-mF)*(mB-mF);
        if (vb>varMax){ varMax=vb; thr=t; }
    }

    std::vector<uint8_t> mask((size_t)w*h, 0);
    for (int i=0;i<w*h;++i) mask[i] = (in[i] <= thr) ? 1 : 0;
    dilate3x3(mask,w,h);

    // 2) Integralbilder: Summe & Zählung über Nicht-Text
    const int W=w+1, H=h+1;
    std::vector<double> S((size_t)W*H,0.0), C((size_t)W*H,0.0);
    auto I = [&](int x,int y){ return (size_t)y*W + x; };

    auto rect = [&](const std::vector<double>& T, int x0,int y0,int x1,int y1){
        x0 = std::clamp(x0,0,w-1); y0 = std::clamp(y0,0,h-1);
        x1 = std::clamp(x1,0,w-1); y1 = std::clamp(y1,0,h-1);
        size_t A=I(x0,y0), B=I(x1+1,y0), Cc=I(x0,y1+1), D=I(x1+1,y1+1);
        return T[D] - T[B] - T[Cc] + T[A];
    };

    // 3) Lokaler maskierter Mittelwert → Divide
    out.resize((size_t)w*h);

#ifdef _OPENMP
#pragma omp parallel for
#endif
    for (int y=0; y<h; ++y){
        for (int x=0; x<w; ++x){
            int x0=x-radius, y0=y-radius, x1=x+radius, y1=y+radius;
            double sumLocal = rect(S,x0,y0,x1,y1);
            double cntLocal = rect(C,x0,y0,x1,y1);
            float bg = (cntLocal > 1.0) ? (float)(sumLocal / cntLocal) : in[y*w+x];
            float b = std::max(bg, eps);
            out[y*w+x] = clamp255(target * in[y*w+x] / b);
        }
    }
}


} // namespace docenhancer
