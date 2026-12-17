#include "waveRenderer.h"
#include <stdexcept>
#include <algorithm>

WaveRenderer::WaveRenderer(std::size_t ledCount, WaveConfig cfg, std::size_t stripCount)
                        : config(cfg),
                        stripCount(stripCount),
                        stripSize(ledCount + cfg.len - 1),
                        head(0),
                        remainingSteps(0) {
                            if (ledCount <= 0 || cfg.len <= 0 || cfg.len > ledCount || stripCount == 0) {
                                throw std::invalid_argument("invalid argument");
                            }
                            profile.resize(cfg.len, 0);
                            brightness.resize(stripSize * stripCount, 0);
                            configuration();
                        }

void WaveRenderer::configuration() {
    for (std::size_t i = 0; i < profile.size(); i++) {
        profile[i] = (config.bright * (i + 1)) / config.len;
    }
}

std::size_t WaveRenderer::getPhysicalIndex(std::size_t stripIndex,
                                std::size_t index
                                ) const {
                                    if (stripIndex >= stripCount || index >= stripSize) {
                                        throw std::out_of_range("index out of range");
                                    }
                                    return stripIndex * stripSize + (head + index) % stripSize;
                                }

void WaveRenderer::setPixel(std::size_t stripIndex,
                std::size_t index,
                uint8_t value) {
                std::size_t physicalIndex = getPhysicalIndex(stripIndex, index);
                uint16_t current = brightness[physicalIndex];

                uint16_t brightnessSum = current + value + (current * value) / 128;
                brightness[physicalIndex] = brightnessSum > 255 ? 255 : brightnessSum;
                }

void WaveRenderer::drawWave(std::size_t stripIndex, uint8_t bright) {
    for (std::size_t i = 0; i < profile.size(); i++) {
        uint8_t value =
            (bright * (i + 1)) / config.len;

        setPixel(stripIndex, i, value);
    }
    remainingSteps = stripSize;
}

void WaveRenderer::shift() {
    if (remainingSteps == 0) {
        return;
    }
    for (std::size_t i = 0; i < stripCount; i++) {
        brightness[getPhysicalIndex(i, stripSize - 1)] = 0;
    }
    head = (head + stripSize - 1) % stripSize;
    remainingSteps--;
}

uint8_t WaveRenderer::getBrightnessPixel (std::size_t stripIndex, std::size_t index) const {
    return brightness[getPhysicalIndex(stripIndex, index)];
}

std::size_t WaveRenderer::getOffset() const {
    return config.len - 1;
}