// src/step2_deskew/skew.cpp
/// \file skew.cpp
/// \brief Implementierung von Deskew (Schiefekorrektur).
///
/// - Winkel-Schätzung über Projektionen (Varianz der Zeilensummen).
/// - Rotation mit bilinearer Interpolation.
/// - Downsampling beschleunigt die Winkelsuche.
/// - Ränder werden mit konstantem Wert (weiß) gefüllt.

#include "docenhancer/step2_deskew/skew.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <numeric>
#include <utility>

#ifdef DOCENHANCER_USE_OPENMP
#include <omp.h>
#endif

namespace docenhancer {

static inline float deg2rad(float d){ return d * 3.14159265358979323846f / 180.0f; }
static inline int   idx(int x,int y,int w){ return y*w + x; }

/// \brief Bilineares Sampling aus Grauwertbild.
static inline float sample_bilinear(const std::vector<float>& a, int w, int h, float x, float y, float fill){
    if (x < 0.f || y < 0.f || x > (float)(w-1) || y > (float)(h-1)) return fill;
    int x0 = (int)std::floor(x); int y0 = (int)std::floor(y);
    int x1 = std::min(x0+1, w-1); int y1 = std::min(y0+1, h-1);
    float tx = x - x0; float ty = y - y0;
    float v00 = a[idx(x0,y0,w)]; float v10 = a[idx(x1,y0,w)];
    float v01 = a[idx(x0,y1,w)]; float v11 = a[idx(x1,y1,w)];
    float v0 = v00*(1-tx) + v10*tx;
    float v1 = v01*(1-tx) + v11*tx;
    return v0*(1-ty) + v1*ty;
}

/// \brief Rotation eines Grauwertbilds mit bilinearer Interpolation.
void deskew_rotate(const std::vector<float>& in, std::vector<float>& out,
                   int w, int h, float angle_deg, float fill){
    if (w<=0 || h<=0) throw std::runtime_error("deskew_rotate: bad size");
    if ((int)in.size()!=w*h) throw std::runtime_error("deskew_rotate: size mismatch");
    out.assign(w*h, fill);
    float ang = deg2rad(angle_deg);
    float cosA = std::cos(ang), sinA = std::sin(ang);
    float cx = (w-1)*0.5f, cy = (h-1)*0.5f;

    #ifdef DOCENHANCER_USE_OPENMP
    #pragma omp parallel for if(!omp_in_parallel())
    #endif
    for (int y=0;y<h;++y){
        for (int x=0;x<w;++x){
            float dx = x - cx, dy = y - cy;
            // inverse Mapping (dst->src)
            float sx =  cosA*dx + sinA*dy + cx;
            float sy = -sinA*dx + cosA*dy + cy;
            out[idx(x,y,w)] = sample_bilinear(in,w,h,sx,sy,fill);
        }
    }
}

/// \brief Downsampling (Nearest Neighbor) zur Beschleunigung der Winkelsuche.
static void downsample_fast(const std::vector<float>& in, int w, int h,
                            std::vector<float>& out, int& W, int& H, int max_side=1024){
    float scale = 1.0f;
    int M = std::max(w,h);
    if (M > max_side) scale = (float)max_side / (float)M;
    W = std::max(1, (int)std::round(w*scale));
    H = std::max(1, (int)std::round(h*scale));
    out.assign(W*H, 255.f);

    #ifdef DOCENHANCER_USE_OPENMP
    #pragma omp parallel for if(!omp_in_parallel())
    #endif
    for (int y=0;y<H;++y){
        int sy = std::min(h-1, (int)std::floor(y/scale));
        for (int x=0;x<W;++x){
            int sx = std::min(w-1, (int)std::floor(x/scale));
            out[idx(x,y,W)] = in[idx(sx,sy,w)];
        }
    }
}

/// \brief Score-Funktion: Varianz der invertierten Zeilensummen.
static double row_variance_score(const std::vector<float>& a, int w, int h){
    std::vector<double> sums(h,0.0);

    #ifdef DOCENHANCER_USE_OPENMP
    #pragma omp parallel for if(!omp_in_parallel())
    #endif
    for (int y=0;y<h;++y){
        double s=0;
        for (int x=0;x<w;++x){ s += (255.0 - a[idx(x,y,w)]); } // invert
        sums[y]=s;
    }

    double mean = std::accumulate(sums.begin(), sums.end(), 0.0) / std::max(1,h);
    double var = 0.0;

    #ifdef DOCENHANCER_USE_OPENMP
    #pragma omp parallel for reduction(+:var) if(!omp_in_parallel())
    #endif
    for (int y=0;y<h;++y){
        double d = sums[y] - mean;
        var += d*d;
    }
    var/=h;
    return var;
}

/// \brief Schätzung des Schiefewinkels (Grobsuche + Feinsuche).
float estimate_skew_deg(const std::vector<float>& gray, int w, int h,
                        float max_abs_deg, float step_deg, float refine_deg){
    if (w<=0 || h<=0) throw std::runtime_error("estimate_skew_deg: bad size");
    if ((int)gray.size()!=w*h) throw std::runtime_error("estimate_skew_deg: size mismatch");

    // Downsample zur Beschleunigung
    std::vector<float> ds; int W=w, H=h; downsample_fast(gray,w,h,ds,W,H,1024);

    // Grobsuche (parallel)
    auto scan = [&](float step){
        double bestScore=-1.0; float bestAngle=0.f;
        int n = (int)std::floor((2*max_abs_deg)/step + 0.5f);

        #ifdef DOCENHANCER_USE_OPENMP
        #pragma omp parallel
        {
            double tBestScore = -1.0; float tBestAngle = 0.f;
            #pragma omp for schedule(static)
            for (int i=0; i<=n; ++i){
                float a = -max_abs_deg + i*step;
                std::vector<float> rot; rot.assign((size_t)W*H,255.f);
                deskew_rotate(ds, rot, W, H, a, 255.f);
                double score = row_variance_score(rot, W, H);
                if (score>tBestScore){ tBestScore=score; tBestAngle=a; }
            }
            #pragma omp critical
            { if (tBestScore>bestScore){ bestScore=tBestScore; bestAngle=tBestAngle; } }
        }
        #else
        for (int i=0; i<=n; ++i){
            float a = -max_abs_deg + i*step;
            std::vector<float> rot; rot.assign((size_t)W*H,255.f);
            deskew_rotate(ds, rot, W, H, a, 255.f);
            double score = row_variance_score(rot, W, H);
            if (score>bestScore){ bestScore=score; bestAngle=a; }
        }
        #endif
        return std::pair<float,double>(bestAngle,bestScore);
    };

    auto coarse = scan(step_deg);
    float a0 = coarse.first;

    // Feinsuche um a0 (parallel)
    float refine=std::max(0.01f, refine_deg);
    float from = a0 - std::max(1.0f, 3*refine);
    float to   = a0 + std::max(1.0f, 3*refine);
    int nFine = (int)std::floor((to-from)/refine + 0.5f);

    double bestScore=-1.0; float bestAngle=a0;

    #ifdef DOCENHANCER_USE_OPENMP
    #pragma omp parallel
    {
        double tBestScore = -1.0; float tBestAngle = a0;
        #pragma omp for schedule(static)
        for (int i=0; i<=nFine; ++i){
            float a = from + i*refine;
            std::vector<float> rot; rot.assign((size_t)W*H,255.f);
            deskew_rotate(ds, rot, W, H, a, 255.f);
            double score = row_variance_score(rot, W, H);
            if (score>tBestScore){ tBestScore=score; tBestAngle=a; }
        }
        #pragma omp critical
        { if (tBestScore>bestScore){ bestScore=tBestScore; bestAngle=tBestAngle; } }
    }
    #else
    for (int i=0; i<=nFine; ++i){
        float a = from + i*refine;
        std::vector<float> rot; rot.assign((size_t)W*H,255.f);
        deskew_rotate(ds, rot, W, H, a, 255.f);
        double score = row_variance_score(rot, W, H);
        if (score>bestScore){ bestScore=score; bestAngle=a; }
    }
    #endif

    return bestAngle;
}

} // namespace docenhancer
