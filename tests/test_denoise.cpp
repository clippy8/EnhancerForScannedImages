#include <catch2/catch_all.hpp>
#include "docenhancer/step1_denoise/gaussian.h"
using namespace docenhancer;

TEST_CASE("Gaussian spreads peak", "[denoise]") {
    int w=5,h=1; std::vector<float> g={0,0,255,0,0};
    std::vector<float> out; gaussian_blur(g,out,w,1,1.0f);
    REQUIRE(out[2] < 255.f);
    REQUIRE(out[1] > 0.f);
    REQUIRE(out[3] > 0.f);
}