#pragma once
#include <cstdint>
#include <cstddef>
#include "waveRenderer.h"

class LightingController {
    private:
    WaveRenderer& renderer;

    std::size_t stripCount;
    std::size_t currentStrip = 0;

    uint32_t lastShiftTime = 0;
    uint32_t lastWaveTime = 0;

    static constexpr uint32_t minShiftInterval = 30;
    static constexpr uint32_t maxShiftInterval = 60;
    uint32_t shiftInterval = maxShiftInterval;
    static constexpr uint32_t minWaveInterval = 50;
    static constexpr uint32_t maxWaveInterval = 500;
    static constexpr uint32_t minAmplitude = 0;
    static constexpr uint32_t maxAmplitude = 2000000;

    uint32_t waveInterval = maxWaveInterval;

    uint32_t calculateInterval(uint32_t amplitude) const;
    uint32_t calculateShiftInterval(uint32_t amplitude) const;

    public:
    LightingController(
        WaveRenderer& renderer,
        std::size_t stripCount
    );

    bool update(uint32_t amplitude, uint32_t now);
};