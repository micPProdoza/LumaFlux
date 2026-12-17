#pragma once

#include <Arduino.h>
#include <driver/i2s.h>

class MicrophoneController {
private:
    static constexpr int sampleRate = 16000;
    static constexpr int bufferSize = 640;

    int32_t buffer[bufferSize];

    uint32_t leftAmplitude = 0;
    uint32_t rightAmplitude = 0;

public:
    bool begin();
    bool update();

    uint32_t getLeftAmplitude() const;
    uint32_t getRightAmplitude() const;
    uint32_t getAmplitude() const;
};