#include <catch2/catch_all.hpp>
#include "docenhancer/step3_background/background.h"
using namespace docenhancer;

TEST_CASE("Background subtract basic", "[background]"){
    int w=8,h=1; std::vector<float> in = {120,120,120,200,200,120,120,120};
    std::vector<float> out; background_subtract(in,out,w,h,3.0f,128.0f);
    REQUIRE((int)out.size()==w*h);
}

TEST_CASE("Background divide basic", "[background]"){
    int w=4,h=1; std::vector<float> in = {100,110,120,130};
    std::vector<float> out; background_divide(in,out,w,h,2.0f,128.0f,1e-3f);
    REQUIRE((int)out.size()==w*h);
}