#pragma once
#include <string>

namespace docenhancer {

    struct Options {
        // I/O
        std::string input;
        std::string output;
        bool save_intermediate = false;
        std::string interm_dir;

        // Step 1 – Denoise
        std::string denoise = "none"; // none|median|gauss|nlm
        float denoise_sigma = 1.0f;    // gauss
        int nlm_patch = 1;             // optional
        int nlm_search = 5;            // optional
        float nlm_h = 12.0f;           // optional

        // Step 2 – Deskew
        bool deskew = false;
        float deskew_max_deg = 12.0f;
        float deskew_step_deg = 0.5f;
        float deskew_refine_deg = 0.1f;

        // Step 3 – Background
        std::string bg_mode = "off";   // off|subtract|divide
        float bg_sigma = 20.0f;
        float bg_offset = 128.0f;      // subtract
        float bg_target = 128.0f;      // divide

        // Step 4 – Contrast
        bool unsharp = false;          // Unsharp
        float unsharp_sigma = 1.0f;
        float unsharp_amount = 1.0f;

        bool clahe = false;            // CLAHE
        int clahe_tile_w = 64;
        int clahe_tile_h = 64;
        float clahe_clip = 2.0f;

        // Step 5 – Binarize
        std::string binarize = "none"; // none|otsu|sauvola|nick
        int window = 31;
        float k = 0.5f;                // Sauvola default; für NICK gern -0.2 setzen
        float R = 128.0f;              // Sauvola dynamic range

        bool show_help = false;
    };

    Options parse_args(int argc, char** argv);
    std::string help_text();

} // namespace docenhancer