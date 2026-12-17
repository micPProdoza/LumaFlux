#pragma once
#include <cstdint>

struct CRGB {
    uint8_t r;
    uint8_t g;
    uint8_t b;

    CRGB(uint32_t color = 0)
        : r((color >> 16) & 0xFF),
          g((color >> 8) & 0xFF),
          b(color & 0xFF) {}

    CRGB(uint8_t red, uint8_t green, uint8_t blue)
        : r(red), g(green), b(blue) {}

    CRGB& nscale8(uint8_t scale) {
        r = (r * (scale + 1)) >> 8;
        g = (g * (scale + 1)) >> 8;
        b = (b * (scale + 1)) >> 8;
        return *this;
    }
};