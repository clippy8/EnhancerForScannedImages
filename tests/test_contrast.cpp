#include <catch2/catch_all.hpp>
#include "docenhancer/step4_contrast/unsharp.h"
#include "docenhancer/step4_contrast/clahe.h"
using namespace docenhancer;

TEST_CASE("Unsharp basic", "[contrast]"){
    int w=5,h=1; std::vector<float> g = {50,50,200,50,50};
    std::vector<float> out; unsharp_mask(g,out,w,h,1.0f,1.0f);
    REQUIRE(out[2] >= g[2]);
}

TEST_CASE("CLAHE improves local contrast", "[contrast]"){
    int w=64,h=64; std::vector<float> g(w*h, 100.f);
    for (int x=0;x<w;++x) g[32*w + x] = 60.f; // dunkle Linie
    std::vector<float> out; clahe(g,out,w,h,32,32,2.0f,256);
    REQUIRE( std::fabs(out[32*w + w/2] - g[32*w + w/2]) >= 1.0f );

}