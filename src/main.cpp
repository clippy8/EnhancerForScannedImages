/// \file main.cpp
/// \brief CLI-Einstiegspunkt für docenhancer.
///
/// Ablauf:
///   1. Eingabe-PPM laden, in Graustufen konvertieren
///   2. Optional: Deskew (Rotation)
///   3. Optional: Denoise (Gaussian oder NLM)
///   4. Optional: Hintergrund-Korrektur (Subtract / Divide edge-aware)
///   5. Optional: Kontrastverstärkung (Unsharp / CLAHE)
///   6. Optional: Binarisierung (Otsu / Sauvola / NICK)
///   7. Ausgabe als PPM schreiben
///
/// Zwischenstände können pro Schritt gespeichert werden.

#include <iostream>
#include <filesystem>

#include "docenhancer/cli.h"
#include "docenhancer/io/ppm.h"
#include "docenhancer/io/image.h"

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

namespace fs = std::filesystem;
using namespace docenhancer;

/// \brief Speichert eine Graustufen-Zwischenstufe als PPM-Datei.
/// \param dir Zielverzeichnis (wird bei Bedarf erzeugt)
/// \param name Dateiname innerhalb von dir
/// \param img  Graustufenbild (0..255 floats)
/// \param w,h  Bildabmessungen
static void save_stage(const std::string& dir, const std::string& name,
                       const std::vector<float>& img, int w, int h){
    if (dir.empty()) return;
    fs::create_directories(dir);
    write_ppm((fs::path(dir)/name).string(), grayscale_to_rgb(img,w,h));
}

/// \brief Haupt-Entry-Point. Parst CLI-Optionen, führt Pipeline aus und schreibt Resultat.
int main(int argc, char** argv){
    try{
        Options opt = parse_args(argc, argv);
        if (opt.show_help){ std::cout << help_text(); return 0; }
        if (opt.input.empty() || opt.output.empty()){
            std::cerr << "--input/--output required. Use --help.\n"; return 2;
        }

        // ---- Step 0: Input laden ----
        auto inRGB = read_ppm(opt.input);
        int w=inRGB.width, h=inRGB.height;
        auto work = to_grayscale(inRGB); // float 0..255
        if (opt.save_intermediate) save_stage(opt.interm_dir, "01_gray.ppm", work, w, h);

        // ---- Step 2: Deskew zuerst ----
        if (opt.deskew){
            float a = estimate_skew_deg(work, w, h,
                                        opt.deskew_max_deg,
                                        opt.deskew_step_deg,
                                        opt.deskew_refine_deg);
            std::vector<float> rot;
            deskew_rotate(work, rot, w, h, -a, 255.f);
            work.swap(rot);
            if (opt.save_intermediate) save_stage(opt.interm_dir, "02_deskew.ppm", work, w, h);
        }

        // ---- Step 1: Denoise jetzt NACH der Rotation ----
        {
            std::vector<float> tmp;
            if (opt.denoise=="gauss") {
                gaussian_blur(work, tmp, w, h, opt.denoise_sigma); work.swap(tmp);
            } else if (opt.denoise=="nlm") {
                nlm_denoise(work, tmp, w, h, opt.nlm_patch, opt.nlm_search, opt.nlm_h); work.swap(tmp);
            }
        }

        // ---- Step 3: Background ----
        if (opt.bg_mode=="subtract"){
            std::vector<float> tmp;
            background_subtract(work,tmp,w,h,opt.bg_sigma,opt.bg_offset);
            work.swap(tmp);
        } else if (opt.bg_mode=="divide"){
            std::vector<float> tmp;
            // radius ≈ 25 für window≈51
            background_divide_edgeaware(work, tmp, w, h, 25, opt.bg_target, 1e-3f);
            work.swap(tmp);
        }
        if (opt.save_intermediate) save_stage(opt.interm_dir, "03_background.ppm", work, w, h);

        // ---- Step 4: Contrast ----
        if (opt.unsharp){
            std::vector<float> tmp;
            unsharp_mask(work,tmp,w,h,opt.unsharp_sigma,opt.unsharp_amount);
            work.swap(tmp);
        }
        if (opt.clahe){
            std::vector<float> tmp;
            clahe(work,tmp,w,h,opt.clahe_tile_w,opt.clahe_tile_h,opt.clahe_clip,256);
            work.swap(tmp);
        }
        if (opt.save_intermediate) save_stage(opt.interm_dir, "04_contrast.ppm", work, w, h);

        // ---- Step 5: Binarize ----
        std::vector<float> out;
        if (opt.binarize=="otsu"){
            float T = otsu_threshold(work);
            apply_threshold(work,out,T);
        } else if (opt.binarize=="sauvola"){
            sauvola(work,out,w,h,opt.window,opt.k,opt.R);
        } else if (opt.binarize=="nick"){
            // Für NICK sind typische k negativ (z. B. -0.2)
            nick(work,out,w,h,opt.window,opt.k);
        } else {
            out = work; // keine Binarisierung
        }
        if (opt.save_intermediate) save_stage(opt.interm_dir, "05_binarized.ppm", out, w, h);

        // ---- Output ----
        write_ppm(opt.output, grayscale_to_rgb(out,w,h));
        std::cout << "Wrote: " << opt.output << "\n";
        return 0;
    } catch (const std::exception& e){
        std::cerr << "Error: " << e.what() << "\n"; return 1;
    }
}
