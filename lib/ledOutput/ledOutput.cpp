#include "ledOutput.h"
#include <stdexcept>

LedOutput::LedOutput(std::size_t strips, std::size_t lcount, CRGB color):
                    stripCount(strips),
                    ledCount(lcount),
                    baseColor(color) {
                        strips == 0 || lcount == 0 || strips > MAX_LEDS / lcount ? 
                            throw std::invalid_argument("kuda tebe stol'ko?") : leds.resize(stripCount * lcount, 0);
                        for (size_t i = 0; i < colorLUT.size(); i++) {
                            colorLUT[i] = baseColor;
                            colorLUT[i].nscale8(static_cast<uint8_t>(i));
                        }
                    }

void LedOutput::render(const WaveRenderer& renderer) {
    std::size_t const offset = renderer.getOffset();
    for (size_t i = 0; i < stripCount; i++) {
        for (size_t j = 0; j < ledCount; j++) {
            size_t index = i * ledCount + j;
            uint8_t renderBright = renderer.getBrightnessPixel(i, j + offset);
            leds[index] = colorLUT[renderBright]; 
        }
    }
}

const std::vector<CRGB>& LedOutput::getLeds() const {
    return leds;
}

std::vector<CRGB>& LedOutput::getLeds() {
    return leds;
}