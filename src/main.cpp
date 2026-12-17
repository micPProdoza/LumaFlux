#include <Arduino.h>
#include <FastLED.h>
#include <atomic>

#include "microphoneController.h"
#include "waveRenderer.h"
#include "ledOutput.h"
#include "lightingController.h"

constexpr std::size_t stripCount = 6;
constexpr std::size_t ledCount = 50;

const CRGB baseColor(255, 255, 106);

WaveConfig config{255, 9};

WaveRenderer renderer(ledCount, config, stripCount);
LedOutput output(stripCount, ledCount, baseColor);
LightingController lighting(renderer, stripCount);
MicrophoneController microphone;

bool microphoneReady = false;
std::atomic<uint32_t> amplitude{0};

void microphoneTask(void* parameter) {
    while (true) {
        if (microphoneReady && microphone.update()) {
        amplitude.store(microphone.getAmplitude());
        }
        vTaskDelay(1);
    }
}

void setup() {
    Serial.begin(115200);

    auto& leds = output.getLeds();

    FastLED.addLeds<WS2812B, 18, GRB>(
        leds.data(), ledCount);

    FastLED.addLeds<WS2812B, 19, GRB>(
        leds.data() + ledCount, ledCount);

    FastLED.addLeds<WS2812B, 21, GRB>(
        leds.data() + 2 * ledCount, ledCount);

    FastLED.addLeds<WS2812B, 22, GRB>(
        leds.data() + 3 * ledCount, ledCount);

    FastLED.addLeds<WS2812B, 23, GRB>(
        leds.data() + 4 * ledCount, ledCount);

    FastLED.addLeds<WS2812B, 25, GRB>(
        leds.data() + 5 * ledCount, ledCount);

    FastLED.setBrightness(40);
    FastLED.clear(true);

    microphoneReady = microphone.begin();

    if (!microphoneReady) {
        Serial.println("Microphone init failed");
    } else {
        BaseType_t result = xTaskCreatePinnedToCore(
            microphoneTask,
            "Microphone",
            8192, //8КБ оперативки
            nullptr, // микрофон глобальный, указатель не надо
            1, // приоритет задачи
            nullptr, //это нам пока не надо, не плодим сущности
            0); //номер ядра

        if (result != pdPASS) {
            Serial.println("Microphone task creation failed");
        }
    }
}

void loop() {
    
    uint32_t now = millis();

    if (lighting.update(amplitude.load(), now)) {
        output.render(renderer);

        // Отключаем неисправный светодиод
        output.getLeds()[5 * ledCount + 42] = CRGB::Black;

        FastLED.show();
    }
}