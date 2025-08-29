#include <catch2/catch_all.hpp>
#include "docenhancer/step5_binarization/otsu.h"
#include "docenhancer/step5_binarization/sauvola.h"
#include "docenhancer/step5_binarization/nick.h"
#include "docenhancer/step5_binarization/threshold_utils.h"
using namespace docenhancer;

TEST_CASE("Otsu bimodal", "[binarize]"){
    std::vector<float> g(200,0.f); for (int i=100;i<200;++i) g[i]=255.f;
    float T = otsu_threshold(g);
    REQUIRE(T >= 0.f);
    REQUIRE(T <= 255.f);
}

TEST_CASE("Sauvola small window", "[binarize]"){
    int w=5,h=5; std::vector<float> g(w*h, 200.f);
    for (int i=0;i<5;++i){ g[2*w+i]=20.f; g[i*w+2]=20.f; }
    std::vector<float> out; sauvola(g,out,w,h,3,0.5f,128.f);
    REQUIRE(out[2*w+2]==0.f);
}

TEST_CASE("NICK small window", "[binarize]"){
    int w=5,h=5; std::vector<float> g(w*h, 200.f);
    for (int i=0;i<5;++i){ g[2*w+i]=20.f; g[i*w+2]=20.f; }
    std::vector<float> out; nick(g,out,w,h,3,-0.2f);
    REQUIRE(out[2*w+2]==0.f);
}