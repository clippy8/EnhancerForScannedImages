/// \file clahe.cpp
/// \brief Implementierung von CLAHE (Contrast Limited Adaptive Histogram Equalization).
///
/// - Histogramm pro Kachel (Tile), Cliplimit begrenzt Rauschverstärkung.
/// - 256-Bin-Spezialpfad: schnelle Zählung, integer CDF, privat pro Thread.
/// - Bilineare Interpolation der vier Nachbarkacheln.
/// - Parallelisierung über Kacheln und Zeilen (OpenMP).

#include "docenhancer/step4_contrast/clahe.h"
#include <algorithm>
#include <array>       // <-- wichtig: std::array
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

#ifdef DOCENHANCER_USE_OPENMP
#include <omp.h>
#endif

namespace docenhancer {

static inline int idx(int x,int y,int w){ return y*w + x; }
static inline int clamp255_i(int v){ return v < 0 ? 0 : (v > 255 ? 255 : v); }

static inline int clip_limit_to_abs(float clip, int tile_area, int nbins){
    if (clip <= 0.f) return tile_area; // „kein Clip“
    int limit = (int)std::floor(clip * ((double)tile_area / (double)nbins));
    return std::max(1, limit);
}

template<class THist>
static inline void clip_and_redistribute(THist* hist, int nbins, int limit){
    int excess = 0;
    for (int i=0;i<nbins;++i){
        if (hist[i] > limit){
            excess += (hist[i] - limit);
            hist[i] = (THist)limit;
        }
    }
    if (excess == 0) return;
    int add = excess / nbins;
    int rem = excess % nbins;
    for (int i=0;i<nbins;++i) hist[i] = (THist)(hist[i] + add);
    for (int i=0;i<rem;  ++i) hist[i] = (THist)(hist[i] + 1);
}

template<class THist>
static inline void hist_to_lut(const THist* hist, int nbins, int tile_area, uint8_t* map){
    int acc = 0;
    const int half = tile_area >> 1;
    for (int i=0;i<nbins;++i){
        acc += (int)hist[i];
        int v = (acc * 255 + half) / tile_area;
        map[i] = (uint8_t)(v < 0 ? 0 : (v > 255 ? 255 : v));
    }
}

static inline void tile_map_256(const std::vector<float>& in,
                                int x0,int y0,int tw,int th,int w,
                                float clip, uint8_t* map){
    const int nbins = 256;
    const int tile_area = tw * th;
    const int limit = clip_limit_to_abs(clip, tile_area, nbins);

    uint16_t hist[256];
    std::memset(hist, 0, sizeof(hist));

    for (int y=0; y<th; ++y){
        const float* row = &in[idx(x0, y0+y, w)];
        for (int x=0; x<tw; ++x){
            int v = clamp255_i((int)row[x]);
            hist[v]++;
        }
    }
    clip_and_redistribute<uint16_t>(hist, nbins, limit);
    hist_to_lut<uint16_t>(hist, nbins, tile_area, map);
}

static inline void tile_map_generic(const std::vector<float>& in,
                                    int x0,int y0,int tw,int th,int w,
                                    float clip, int nbins, std::vector<uint8_t>& map){
    const int tile_area = tw * th;
    const int limit = clip_limit_to_abs(clip, tile_area, nbins);

    std::vector<int> hist(nbins, 0);
    const float scale = (float)(nbins - 1) / 255.f;

    for (int y=0; y<th; ++y){
        const float* row = &in[idx(x0, y0+y, w)];
        for (int x=0; x<tw; ++x){
            int v = clamp255_i((int)row[x]);
            int b = (int)(v * scale + 0.5f);
            hist[b]++;
        }
    }
    clip_and_redistribute<int>(hist.data(), nbins, limit);

    map.resize(nbins);
    int acc = 0;
    const int half = tile_area >> 1;
    for (int i=0;i<nbins;++i){
        acc += hist[i];
        int v = (acc * 255 + half) / tile_area;
        map[i] = (uint8_t)(v < 0 ? 0 : (v > 255 ? 255 : v));
    }
}

void clahe(const std::vector<float>& in,
           std::vector<float>& out,
           int w, int h,
           int tile_w, int tile_h,
           float clip_limit, int nbins)
{
    if (w<=0 || h<=0) throw std::runtime_error("clahe: bad size");
    if ((int)in.size() != w*h) throw std::runtime_error("clahe: size mismatch");
    if (tile_w<=0 || tile_h<=0) throw std::runtime_error("clahe: bad tile size");
    if (nbins < 2) throw std::runtime_error("clahe: nbins must be >=2");

    out.assign(w*h, 0.f);

    const int gx = (w + tile_w - 1) / tile_w;
    const int gy = (h + tile_h - 1) / tile_h;

    std::vector< std::vector<uint8_t> > maps_generic;
    std::vector< std::array<uint8_t,256> > maps256;

    const bool fast256 = (nbins == 256);

    if (fast256) {
        maps256.resize((size_t)gx*gy);
        #ifdef DOCENHANCER_USE_OPENMP
        #pragma omp parallel for collapse(2) schedule(static)
        #endif
        for (int ty=0; ty<gy; ++ty){
            for (int tx=0; tx<gx; ++tx){
                const int x0 = tx*tile_w;
                const int y0 = ty*tile_h;
                const int tw = std::min(tile_w, w - x0);
                const int th = std::min(tile_h, h - y0);
                auto& map = maps256[(size_t)ty*gx + tx];
                tile_map_256(in, x0, y0, tw, th, w, clip_limit, map.data());
            }
        }
    } else {
        maps_generic.resize((size_t)gx*gy, std::vector<uint8_t>(nbins,0));
        #ifdef DOCENHANCER_USE_OPENMP
        #pragma omp parallel for collapse(2) schedule(static)
        #endif
        for (int ty=0; ty<gy; ++ty){
            for (int tx=0; tx<gx; ++tx){
                const int x0 = tx*tile_w;
                const int y0 = ty*tile_h;
                const int tw = std::min(tile_w, w - x0);
                const int th = std::min(tile_h, h - y0);
                auto& map = maps_generic[(size_t)ty*gx + tx];
                tile_map_generic(in, x0, y0, tw, th, w, clip_limit, nbins, map);
            }
        }
    }

    #ifdef DOCENHANCER_USE_OPENMP
    #pragma omp parallel for schedule(static)
    #endif
    for (int y=0; y<h; ++y){
        const float fy = (float)y / (float)tile_h;
        const int yb = std::min((int)std::floor(fy), gy-1);
        const int yb2 = std::min(yb+1, gy-1);
        const float wy = fy - yb;

        for (int x=0; x<w; ++x){
            const float fx = (float)x / (float)tile_w;
            const int xb = std::min((int)std::floor(fx), gx-1);
            const int xb2 = std::min(xb+1, gx-1);
            const float wx = fx - xb;

            int v = clamp255_i((int)in[idx(x,y,w)]);

            float m00, m10, m01, m11;
            if (fast256){
                const auto& a00 = maps256[(size_t)yb * gx + xb];
                const auto& a10 = maps256[(size_t)yb * gx + xb2];
                const auto& a01 = maps256[(size_t)yb2* gx + xb];
                const auto& a11 = maps256[(size_t)yb2* gx + xb2];
                m00 = a00[v]; m10 = a10[v]; m01 = a01[v]; m11 = a11[v];
            } else {
                const auto& a00 = maps_generic[(size_t)yb * gx + xb];
                const auto& a10 = maps_generic[(size_t)yb * gx + xb2];
                const auto& a01 = maps_generic[(size_t)yb2* gx + xb];
                const auto& a11 = maps_generic[(size_t)yb2* gx + xb2];
                int b = (int)std::lround( (double)v / 255.0 * (nbins-1) );
                m00 = a00[b]; m10 = a10[b]; m01 = a01[b]; m11 = a11[b];
            }

            float a = (1-wx)*(1-wy) * m00
                    + wx*(1-wy)    * m10
                    + (1-wx)*wy    * m01
                    + wx*wy        * m11;
            out[idx(x,y,w)] = a;
        }
    }
}

} // namespace docenhancer
