// bench/bench.cpp
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <algorithm>

#include "docenhancer/step1_denoise/gaussian.h"
#include "docenhancer/step1_denoise/nlm.h"
#include "docenhancer/step2_deskew/skew.h"
#include "docenhancer/step3_background/background.h"
#include "docenhancer/step4_contrast/unsharp.h"
#include "docenhancer/step4_contrast/clahe.h"
#include "docenhancer/step5_binarization/otsu.h"
#include "docenhancer/step5_binarization/sauvola.h"
#include "docenhancer/step5_binarization/nick.h"
#include "docenhancer/step5_binarization/threshold_utils.h"
// Optional Deskew (kann teuer sein, daher kleineres Bild nehmen, wenn du es messen willst)
// #include "docenhancer/step2_deskew/skew.h"

using namespace docenhancer;

static double median(std::vector<double> v){
    std::sort(v.begin(), v.end());
    return v[v.size()/2];
}

template<class F>
static double bench_ms(F&& fn, int warmups=1, int samples=5){
    for(int i=0;i<warmups;i++) fn();
    std::vector<double> ms; ms.reserve(samples);
    for(int i=0;i<samples;i++){
        auto t0 = std::chrono::high_resolution_clock::now();
        fn();
        auto t1 = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double,std::milli> dt = t1 - t0;
        ms.push_back(dt.count());
    }
    return median(ms);
}

int main(int argc, char** argv){
    // Bildgröße: moderat groß, damit Zahlen stabil sind; passe nach Bedarf an
    int w = 2048, h = 1536;
    if (const char* s = std::getenv("BENCH_WH")) {
        // z.B. BENCH_WH=3000x2000
        int W,H; if (std::sscanf(s, "%dx%d", &W, &H)==2){ w=W; h=H; }
    }

    // Threads stabil halten (Shell: OMP_NUM_THREADS, OMP_DYNAMIC=FALSE usw.)
    std::cerr << "[bench] size=" << w << "x" << h << "\n";

    // Synthetisches Graustufenbild: Hintergrund + sanfter Verlauf + Textlinienrauschen
    std::vector<float> img(w*h, 180.f);
    for(int y=0;y<h;y++){
        for(int x=0;x<w;x++){
            float v = 180.f + 20.f*std::sin((x+y)*0.003f) + ((y%64)==0 ? -40.f : 0.f);
            img[y*w+x] = std::clamp(v, 0.f, 255.f);
        }
    }
    // leichter Rauschanteil
    std::mt19937 rng(42);
    std::normal_distribution<float> N(0.f, 3.f);
    for(auto& v: img){ v = std::clamp(v + N(rng), 0.f, 255.f); }

    auto print = [](const std::string& name, double ms){
        std::cout << std::left << std::setw(28) << name
                  << "  " << std::right << std::setw(8) << std::fixed << std::setprecision(2) << ms << " ms\n";
    };

    std::vector<float> in=img, tmp, out;

    // 1) Gaussian (σ=1.0)
    tmp.clear(); out.clear();
    auto ms_gauss = bench_ms([&]{ gaussian_blur(in, out, w, h, 1.0f); }, 1, 7);
    print("gaussian σ=1.0", ms_gauss);
    in.swap(out);

    // 2) Background subtract (σ=40, offset=128)
    tmp.clear(); out.clear(); in=img;
    auto ms_bg_sub = bench_ms([&]{ background_subtract(in, out, w, h, 40.0f, 128.0f); }, 1, 5);
    print("background subtract σ=40", ms_bg_sub);

    // 3) Background divide (σ=42, target=190)
    tmp.clear(); out.clear(); in=img;
    auto ms_bg_div = bench_ms([&]{ background_divide(in, out, w, h, 42.0f, 190.0f, 1e-3f); }, 1, 5);
    print("background divide σ=42", ms_bg_div);

    // 4) Unsharp (σ=1.0, amount=1.0)
    tmp.clear(); out.clear(); in=img;
    auto ms_unsharp = bench_ms([&]{ unsharp_mask(in, out, w, h, 1.0f, 1.0f); }, 1, 7);
    print("unsharp σ=1.0, amount=1.0", ms_unsharp);

    // 5) CLAHE (tile 32x32, clip=2.0, bins=256)
    tmp.clear(); out.clear(); in=img;
    auto ms_clahe = bench_ms([&]{ clahe(in, out, w, h, 32, 32, 2.0f, 256); }, 1, 5);
    print("clahe 32x32 clip=2.0", ms_clahe);

    // 6) Otsu (nur T) + Apply getrennt
    tmp.clear(); out.clear(); in=img;
    float T_ref = otsu_threshold(in); // einmalig, außerhalb der Messung
    auto ms_otsu_only = bench_ms([&]{ volatile float T = otsu_threshold(in); (void)T; }, 1, 7);
    auto ms_apply_only = bench_ms([&]{ apply_threshold(in, out, T_ref); }, 1, 7);
    print("otsu (threshold only)", ms_otsu_only);
    print("apply threshold only", ms_apply_only);

    float ms_otsu_apply_sum = (float)(ms_otsu_only + ms_apply_only);
    print("otsu + apply (sum)", ms_otsu_apply_sum);



    // 7) Sauvola (window=51, k=0.15, R=128)
    tmp.clear(); out.clear(); in=img;
    auto ms_sauvola = bench_ms([&]{ sauvola(in, out, w, h, 51, 0.15f, 128.f); }, 1, 3);
    print("sauvola win=51 k=0.15", ms_sauvola);

    // 8) NICK (window=51, k=-0.1)
    tmp.clear(); out.clear(); in=img;
    auto ms_nick = bench_ms([&]{ nick(in, out, w, h, 51, -0.1f); }, 1, 3);
    print("nick win=51 k=-0.1", ms_nick);

    // 9) Deskew estimate (max±3°, coarse 0.5°, refine 0.1°)
    //    estimate_skew_deg skaliert intern auf 1024er Kantenlänge herunter.
    {
        std::vector<float> in_ds = img; // wir nehmen das synthetische Bild
        auto ms_deskew_est = bench_ms([&]{
            float ang = estimate_skew_deg(in_ds, w, h, 3.0f, 0.5f, 0.1f);
            (void)ang;
        }, 1, 3);
        print("deskew estimate 3°/0.5°/0.1°", ms_deskew_est);
    }

    // Optional: reine Rotationskosten messen (2° auf vollem Bild)
    {
        std::vector<float> rot;
        auto ms_rotate = bench_ms([&]{
            deskew_rotate(img, rot, w, h, 2.0f, 255.f);
        }, 1, 3);
        print("deskew rotate 2° (full)", ms_rotate);
    }


    // Optional: NLM (sehr teuer, eher auf kleinerem Bild messen)
    // in=img; auto ms_nlm = bench_ms([&]{ nlm_denoise(in, out, w, h, 3, 7, 10.f); }, 1, 1);
    // print("nlm patch=3 search=7", ms_nlm);

    // Optional: Deskew (auf kleinerem Bild, sonst viel Rotation)
    // std::vector<float> ds = img;
    // int W=1024, H=int( (double)h/w * 1024 ); // Downscale für schnellere Messung
    // // -> hier würdest du deinen Downscale-Helper nutzen; weglassen, wenn nicht vorhanden
    // float angle = estimate_skew_deg(ds, W, H, 3.0f, 0.5f, 0.1f);
    // (void)angle;

    return 0;
}
