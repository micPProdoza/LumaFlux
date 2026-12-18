#include "lightingController.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>

LightingController::LightingController(
    WaveRenderer& renderer,
    std::size_t stripCount) : renderer(renderer),
                            stripCount(stripCount) {
    if (stripCount == 0) {
        throw std::invalid_argument("No strips");
    }
}

uint32_t LightingController::calculateInterval(uint32_t amplitude) const {
    if (maxAmplitude == 0) {
        return maxWaveInterval;
    }

    float x = static_cast<float>(
        std::min(amplitude, maxAmplitude)
    ) / maxAmplitude;

    float k = 1.0f - x;
    //расчет частоты рождения волн
    return static_cast<uint32_t>(
    minWaveInterval + (maxWaveInterval - minWaveInterval) * k * k * k * k * k * k * k);
}

uint32_t LightingController::calculateShiftInterval(uint32_t amplitude) const {
    if (maxAmplitude == 0) {
        return minShiftInterval;
    }
    float x = static_cast<float>(std::min(amplitude, maxAmplitude)) / maxAmplitude;
    return static_cast<uint32_t>(minShiftInterval + (maxShiftInterval - minShiftInterval) * x);
}

bool LightingController::update(uint32_t amplitude, uint32_t now) {
    bool changed = false;
    //чувствительность
    amplitude = amplitude > 190000 ? amplitude - 190000 : 0;
    waveInterval = calculateInterval(amplitude);
    shiftInterval = calculateShiftInterval(amplitude);

    if (now - lastShiftTime >= shiftInterval) {
        renderer.shift();
        lastShiftTime = now;
        changed = true;
    }

    if (now - lastWaveTime >= waveInterval) {uint8_t bright = static_cast<uint8_t>
        (130.0f + 125.0f * std::min(amplitude, maxAmplitude)
    / maxAmplitude);
    for (size_t i = 0; i < 3; ++i) {
    renderer.drawWave(
        (currentStrip + i) % stripCount, bright);
    }
        currentStrip = (currentStrip + 1) % stripCount;

        lastWaveTime = now;
        changed = true;
    }
    return changed;
}