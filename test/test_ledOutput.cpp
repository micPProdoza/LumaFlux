#include <iostream>
#include <cassert>
#include <stdexcept>
#include <limits>
#include "ledOutput.h"
#include "waveRenderer.h"

void checkColor(const CRGB& actual, const CRGB& expected) {
    assert(actual.r == expected.r);
    assert(actual.g == expected.g);
    assert(actual.b == expected.b);
}

void checkFrame(const LedOutput& output,
                const WaveRenderer& renderer,
                size_t strips,
                size_t ledCount,
                CRGB baseColor) {

    const auto& leds = output.getLeds();
    assert(leds.size() == strips * ledCount);

    for (size_t i = 0; i < strips; i++) {
        for (size_t j = 0; j < ledCount; j++) {

            uint8_t brightness =
                renderer.getBrightnessPixel(
                    i, j + renderer.getOffset()
                );

            CRGB expected = baseColor;
            expected.nscale8(brightness);

            checkColor(
                leds[i * ledCount + j],
                expected
            );
        }
    }
}

template<typename F>
void expectInvalidArgument(F action) {
    bool thrown = false;

    try {
        action();
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);
}

int main() {

    const size_t strips = 6;
    const size_t ledCount = 50;
    const CRGB color(255, 230, 200);

    WaveConfig config{255, 5};

    WaveRenderer renderer(ledCount, config, strips);
    LedOutput output(strips, ledCount, color);

    // TEST 1: Buffer size
    assert(output.getLeds().size() == 300);
    std::cout << "[PASS] Buffer size\n";

    // TEST 2: Initial black color
    for (const auto& led : output.getLeds()) {
        checkColor(led, CRGB(0, 0, 0));
    }
    std::cout << "[PASS] Initial black color\n";

    // TEST 3: Empty frame
    output.render(renderer);
    checkFrame(output, renderer, strips, ledCount, color);
    std::cout << "[PASS] Empty frame\n";

    // TEST 4: First wave
    renderer.drawWave(0);
    output.render(renderer);

    checkFrame(output, renderer, strips, ledCount, color);
    assert(output.getLeds()[0].r > 0);
    std::cout << "[PASS] First wave\n";

    // TEST 5: Strip isolation
    for (size_t i = 50; i < 300; i++) {
        checkColor(output.getLeds()[i], CRGB(0, 0, 0));
    }
    std::cout << "[PASS] Strip isolation\n";

    // TEST 6: Wave movement
    for (size_t step = 0; step < 10; step++) {
        renderer.shift();
        output.render(renderer);
        checkFrame(output, renderer, strips, ledCount, color);
    }
    std::cout << "[PASS] Wave movement\n";

    // TEST 7: Last strip
    renderer.drawWave(5);
    output.render(renderer);

    checkFrame(output, renderer, strips, ledCount, color);
    assert(output.getLeds()[250].r > 0);
    std::cout << "[PASS] Last strip\n";

    // TEST 8: Overlapping waves
    renderer.drawWave(5);
    renderer.shift();
    renderer.drawWave(5);
    output.render(renderer);

    checkFrame(output, renderer, strips, ledCount, color);
    std::cout << "[PASS] Overlapping waves\n";

    // TEST 9: Complete wave disappearance
    for (size_t step = 0; step < 100; step++) {
        renderer.shift();
        output.render(renderer);
        checkFrame(output, renderer, strips, ledCount, color);
    }

    for (const auto& led : output.getLeds()) {
        checkColor(led, CRGB(0, 0, 0));
    }
    std::cout << "[PASS] Wave disappearance\n";

    // TEST 10: Zero strips
    expectInvalidArgument([&]() {
        LedOutput invalid(0, 50, color);
    });
    std::cout << "[PASS] Zero strips\n";

    // TEST 11: Zero LEDs
    expectInvalidArgument([&]() {
        LedOutput invalid(6, 0, color);
    });
    std::cout << "[PASS] Zero LEDs\n";

    // TEST 12: Maximum allowed size
    LedOutput maximum(100, 50, color);
    assert(maximum.getLeds().size() == 5000);
    std::cout << "[PASS] Maximum allowed size\n";

    // TEST 13: Exceeding maximum size
    expectInvalidArgument([&]() {
        LedOutput invalid(101, 50, color);
    });
    std::cout << "[PASS] Exceeding maximum size\n";

    // TEST 14: Integer overflow protection
    expectInvalidArgument([&]() {
        LedOutput invalid(
            std::numeric_limits<size_t>::max(),
            50,
            color
        );
    });
    std::cout << "[PASS] Integer overflow protection\n";

    // TEST 15: All 256 brightness levels
    for (int b = 0; b < 256; b++) {

        WaveConfig cfg{static_cast<uint8_t>(b), 1};

        WaveRenderer singleRenderer(1, cfg, 1);
        LedOutput singleOutput(1, 1, color);

        singleRenderer.drawWave(0);
        singleOutput.render(singleRenderer);

        CRGB expected = color;
        expected.nscale8(static_cast<uint8_t>(b));

        checkColor(singleOutput.getLeds()[0], expected);
    }
    std::cout << "[PASS] All 256 brightness levels\n";

    std::cout << "\nALL 15 TESTS PASSED!\n";

    return 0;
}