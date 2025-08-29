#include "docenhancer/cli.h"
#include <sstream>
#include <stdexcept>

namespace docenhancer {

[[maybe_unused]] static bool starts_with(const std::string& s, const std::string& p){ return s.rfind(p,0)==0; }

Options parse_args(int argc, char** argv){
    Options o; if (argc<=1){ o.show_help=true; return o; }

    auto need = [&](int &i, int argc, char** argv, const std::string& flag){
        if (i+1>=argc) throw std::runtime_error("Missing value for " + flag);
        return std::string(argv[++i]);
    };

    for (int i=1; i<argc; ++i){
        std::string a(argv[i]);
        if (a=="-h"||a=="--help"||a=="-help") { o.show_help=true; }
        else if (a=="--input")  o.input  = need(i,argc,argv,a);
        else if (a=="--output") o.output = need(i,argc,argv,a);
        else if (a=="--save-intermediate") { o.save_intermediate=true; o.interm_dir = need(i,argc,argv,a); }

        // Step 1 – Denoise
        else if (a=="--denoise") o.denoise = need(i,argc,argv,a);
        else if (a=="--denoise-sigma") o.denoise_sigma = std::stof(need(i,argc,argv,a));
        else if (a=="--nlm-patch")  o.nlm_patch  = std::stoi(need(i,argc,argv,a));
        else if (a=="--nlm-search") o.nlm_search = std::stoi(need(i,argc,argv,a));
        else if (a=="--nlm-h")      o.nlm_h      = std::stof(need(i,argc,argv,a));

        // Step 2 – Deskew
        else if (a=="--deskew")          o.deskew = (need(i,argc,argv,a)!="off");
        else if (a=="--deskew-maxdeg")   o.deskew_max_deg = std::stof(need(i,argc,argv,a));
        else if (a=="--deskew-step")     o.deskew_step_deg = std::stof(need(i,argc,argv,a));
        else if (a=="--deskew-refine")   o.deskew_refine_deg = std::stof(need(i,argc,argv,a));

        // Step 3 – Background
        else if (a=="--bg-mode")   o.bg_mode = need(i,argc,argv,a);
        else if (a=="--bg-sigma")  o.bg_sigma = std::stof(need(i,argc,argv,a));
        else if (a=="--bg-offset") o.bg_offset = std::stof(need(i,argc,argv,a));
        else if (a=="--bg-target") o.bg_target = std::stof(need(i,argc,argv,a));

        // Step 4 – Contrast
        else if (a=="--unsharp")         o.unsharp = (need(i,argc,argv,a)!="off");
        else if (a=="--unsharp-sigma")   o.unsharp_sigma = std::stof(need(i,argc,argv,a));
        else if (a=="--unsharp-amount")  o.unsharp_amount = std::stof(need(i,argc,argv,a));
        else if (a=="--clahe")           o.clahe = (need(i,argc,argv,a)!="off");
        else if (a=="--clahe-tile-w")    o.clahe_tile_w = std::stoi(need(i,argc,argv,a));
        else if (a=="--clahe-tile-h")    o.clahe_tile_h = std::stoi(need(i,argc,argv,a));
        else if (a=="--clahe-clip")      o.clahe_clip   = std::stof(need(i,argc,argv,a));

        // Step 5 – Binarize
        else if (a=="--binarize") o.binarize = need(i,argc,argv,a);
        else if (a=="--window")   o.window   = std::stoi(need(i,argc,argv,a));
        else if (a=="--k")        o.k        = std::stof(need(i,argc,argv,a));
        else if (a=="--R")        o.R        = std::stof(need(i,argc,argv,a));

        else throw std::runtime_error("Unknown option: "+a);
    }
    return o;
}

std::string help_text(){
    std::ostringstream os;
    os << "DocEnhancer CLI\n\n"
       << "Usage: docenhancer_cli --input in.ppm --output out.ppm [options]\n\n"
       << "Required:\n"
       << "  --input <file.ppm>            Input PPM (P6)\n"
       << "  --output <file.ppm>           Output PPM (P6)\n\n"
       << "General:\n"
       << "  --save-intermediate <dir>     Write pipeline stages to dir\n"
       << "  -h | --help                   Show this help\n\n"
       << "Step 1 – Denoise:\n"
       << "  --denoise <none|median|gauss|nlm>   (default: none)\n"
       << "  --denoise-sigma <f>                 sigma for gauss (default: 1.0)\n"
       << "  --nlm-patch <int> --nlm-search <int> --nlm-h <f> (optional)\n\n"
       << "Step 2 – Deskew:\n"
       << "  --deskew <off|on>                    (default: off)\n"
       << "  --deskew-maxdeg <f> --deskew-step <f> --deskew-refine <f>\n\n"
       << "Step 3 – Background:\n"
       << "  --bg-mode <off|subtract|divide>      (default: off)\n"
       << "  --bg-sigma <f>                       (default: 20)\n"
       << "  --bg-offset <f> (subtract)            (default: 128)\n"
       << "  --bg-target <f> (divide)              (default: 128)\n\n"
       << "Step 4 – Contrast:\n"
       << "  --unsharp <off|on>                    (default: off)\n"
       << "  --unsharp-sigma <f> --unsharp-amount <f>\n"
       << "  --clahe <off|on>                      (default: off)\n"
       << "  --clahe-tile-w <int> --clahe-tile-h <int> --clahe-clip <f>\n\n"
       << "Step 5 – Binarize:\n"
       << "  --binarize <none|otsu|sauvola|nick>   (default: none)\n"
       << "  --window <odd int> --k <f> --R <f> (Sauvola only)\n\n"
       << "Examples:\n"
       << "  docenhancer_cli --input in.ppm --output out.ppm \\\n           --denoise gauss --denoise-sigma 1.0 \\\n           --deskew on --bg-mode subtract --bg-sigma 20 \\\n           --clahe on --clahe-tile-w 64 --clahe-tile-h 64 --clahe-clip 2.0 \\\n           --binarize sauvola --window 31 --k 0.5 --R 128 \\\n           --save-intermediate _out/\n";
    return os.str();
}

} // namespace docenhancer