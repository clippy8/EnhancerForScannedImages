#include <fstream>
#include <catch2/catch_all.hpp>
#include "docenhancer/io/ppm.h"
#include "docenhancer/io/image.h"
using namespace docenhancer;

TEST_CASE("PPM roundtrip 8-bit", "[io]") {
    ImageRGB img; img.width=2; img.height=2;
    img.data = { 255,0,0,  0,255,0,  0,0,255,  255,255,255 };
    write_ppm("_tmp8.ppm", img);
    PpmInfo info{};
    auto rd = read_ppm("_tmp8.ppm", &info);
    REQUIRE(info.width==2); REQUIRE(info.height==2);
    REQUIRE(rd.data == img.data);
}

TEST_CASE("PPM header with comments", "[io]") {
    const char raw[] =
        "P6\n# comment A\n3 1\n# comment B\n255\n"
        "\x00\x00\x00\xff\xff\xff\x80\x80\x80";

    { // eigener Scope -> ofstream wird sicher geschlossen, bevor wir lesen
        std::ofstream f("_tmpc.ppm", std::ios::binary);
        f.write(raw, sizeof(raw) - 1);
        f.flush();
    }

    auto rd = read_ppm("_tmpc.ppm");
    REQUIRE(rd.width == 3);
    REQUIRE(rd.height == 1);
    REQUIRE(rd.data[0] == 0);
    REQUIRE(rd.data[3] == 255);
    REQUIRE(rd.data[6] == 128);
}


TEST_CASE("PPM 16-bit input scaled to 8-bit", "[io]") {
    const char hdr[] = "P6\n1 2\n65535\n";
    std::vector<unsigned char> payload = {
        0xff,0xff, 0xff,0xff, 0xff,0xff, // first pixel: 65535
        0x80,0x00, 0x80,0x00, 0x80,0x00  // second: 32768
    };

    { // eigener Scope -> Writer zu, bevor wir lesen
        std::ofstream f("_tmp16.ppm", std::ios::binary);
        f.write(hdr, sizeof(hdr) - 1);
        f.write(reinterpret_cast<const char*>(payload.data()),
                static_cast<std::streamsize>(payload.size()));
        f.flush();
    }

    PpmInfo info{};
    auto rd = read_ppm("_tmp16.ppm", &info);
    REQUIRE(info.maxval == 65535);
    REQUIRE(rd.width == 1);
    REQUIRE(rd.height == 2);
    REQUIRE(rd.data[0] >= 250);           // ~255
    REQUIRE(rd.data[3] >= 120);           // ~128
    REQUIRE(rd.data[3] <= 136);
}

