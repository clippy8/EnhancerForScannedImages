/// \file unsharp.cpp
/// \brief Implementierung der Unsharp Mask (Kontrastverstärkung).
///
/// - Verwendet Gaussian Blur als Basis-Glättung.
/// - Erhöht Kanten, indem der Hochpass-Anteil verstärkt wird.
/// - Clamping sorgt für Begrenzung auf 0..255.

#include "docenhancer/step4_contrast/unsharp.h"
#include "docenhancer/step1_denoise/gaussian.h"  // nutzt gaussian_blur
#include <algorithm>
#include <cmath>
#include <stdexcept>
#ifdef DOCENHANCER_USE_OPENMP
#include <omp.h>
#endif

namespace docenhancer {

    static inline float clampf(float v, float lo=0.f, float hi=255.f){
        return v < lo ? lo : (v > hi ? hi : v);
    }

    void unsharp_mask(const std::vector<float>& in,
                      std::vector<float>& out,
                      int w, int h,
                      float sigma,
                      float amount)
    {
        if (w<=0 || h<=0) throw std::runtime_error("unsharp_mask: bad size");
        if ((int)in.size()!=w*h) throw std::runtime_error("unsharp_mask: size mismatch");
        if (sigma <= 0.f) { out = in; return; }

        std::vector<float> blur;
        gaussian_blur(in, blur, w, h, sigma);
        out.assign(w*h, 0.f);

#ifdef DOCENHANCER_USE_OPENMP
#pragma omp parallel for
#endif
        for (int i=0; i<w*h; ++i) {
            float v = in[i] + amount * (in[i] - blur[i]);
            out[i] = clampf(v);
        }
    }

} // namespace docenhancer
