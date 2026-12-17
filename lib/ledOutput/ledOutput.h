#pragma once
#include <vector>
#include <FastLED.h>
#include <cstddef>
#include <cstdint>
#include <array>
#include "waveRenderer.h"

class LedOutput {
    private:
    std::size_t stripCount; // количество гирлянд
    std::size_t ledCount; //количество светодиодов в гирлянде
    CRGB baseColor; //цвет света
    std::vector<CRGB> leds; //буффер цветао всетодиодов

    std::array<CRGB, 256> colorLUT;

    static constexpr std::size_t MAX_LEDS = 5000;

    public:
    const std::vector<CRGB>& getLeds() const;
    LedOutput(std::size_t strips, std::size_t lcount, CRGB color);
    void render(const WaveRenderer& renderer);
    std::vector<CRGB>& getLeds();
};