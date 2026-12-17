//#include <Arduino.h>
//#include "waveBuffer.h"

//WaveBuffer buffer(100);

//void setup() {}

//void loop() {}

#include <iostream>
#include <cassert>
#include <cstddef>
#include <stdexcept>
#include "waveBuffer.h"

void testWaveBuffer() {
    WaveBuffer waves(65);

    // 1. Проверка размера
    assert(waves.getSize() == 65);
    std::cout << "1. Size: OK" << std::endl;

    // 2. Проверка начального состояния
    for (std::size_t i = 0; i < 65; ++i) {
        assert(!waves.get(i));
    }
    std::cout << "2. Initialization: OK" << std::endl;

    // 3. Создание волны
    waves.spawn();
    assert(waves.get(0));
    assert(!waves.get(1));
    std::cout << "3. Spawn: OK" << std::endl;

    // 4. Сдвиг волны
    waves.shift();
    assert(!waves.get(0));
    assert(waves.get(1));
    std::cout << "4. Shift: OK" << std::endl;

    // 5. Несколько волн одновременно
    waves.spawn();
    waves.shift();

    assert(!waves.get(0));
    assert(waves.get(1));
    assert(waves.get(2));
    std::cout << "5. Multiple waves: OK" << std::endl;

    // 6. Переход через границы 32 бит
    waves.reset();
    waves.spawn();

    for (std::size_t i = 0; i < 65; ++i) {
        for (std::size_t j = 0; j < 65; ++j) {
            assert(waves.get(j) == (i == j));
        }
        waves.shift();
    }
    std::cout << "6. Bit boundaries: OK" << std::endl;

    // 7. Исчезновение волны в конце ленты
    for (std::size_t i = 0; i < 65; ++i) {
        assert(!waves.get(i));
    }
    std::cout << "7. Wave removal: OK" << std::endl;

    // 8. Очистка буфера
    waves.spawn();
    waves.shift();
    waves.spawn();
    waves.reset();

    for (std::size_t i = 0; i < 65; ++i) {
        assert(!waves.get(i));
    }
    std::cout << "8. Reset: OK" << std::endl;

    // 9. Выход за границы
    bool caught = false;

    try {
        waves.get(65);
    } catch (const std::out_of_range&) {
        caught = true;
    }

    assert(caught);
    std::cout << "9. Out of range: OK" << std::endl;

    // 10. Буфер из одного бита
    WaveBuffer single(1);

    single.spawn();
    assert(single.get(0));

    single.shift();
    assert(!single.get(0));

    std::cout << "10. Single bit: OK" << std::endl;

    // 11. Нулевой размер
    caught = false;

    try {
        WaveBuffer empty(0);
    } catch (const std::invalid_argument&) {
        caught = true;
    }

    assert(caught);
    std::cout << "11. Zero size: OK" << std::endl;

    std::cout << "\nALL TESTS PASSED!" << std::endl;
}

//

#include <iostream>
#include <cassert>
#include <stdexcept>
#include "waveRenderer.h"

constexpr std::size_t LED_COUNT = 50;
constexpr std::size_t STRIP_COUNT = 6;
constexpr std::size_t WAVE_LEN = 15;
constexpr std::size_t STRIP_SIZE = 64;

WaveConfig config{255, WAVE_LEN};

void checkEmpty(const WaveRenderer& renderer) {
    for (std::size_t s = 0; s < STRIP_COUNT; s++) {
        for (std::size_t i = 0; i < STRIP_SIZE; i++) {
            assert(renderer.getBrightnessPixel(s, i) == 0);
        }
    }
}

// 1. Initial state
void testInitialState() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    checkEmpty(renderer);

    std::cout << "Test 1 passed\n";
}

// 2. Visible area offset
void testOffset() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    assert(renderer.getOffset() == 14);

    std::cout << "Test 2 passed\n";
}

// 3. Wave profile
void testWaveProfile() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    renderer.drawWave(0);

    for (std::size_t i = 0; i < WAVE_LEN; i++) {
        assert(renderer.getBrightnessPixel(0, i)
               == 17 * (i + 1));
    }

    for (std::size_t i = WAVE_LEN; i < STRIP_SIZE; i++) {
        assert(renderer.getBrightnessPixel(0, i) == 0);
    }

    std::cout << "Test 3 passed\n";
}

// 4. Single shift
void testShift() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    renderer.drawWave(0);
    renderer.shift();

    assert(renderer.getBrightnessPixel(0, 0) == 0);
    assert(renderer.getBrightnessPixel(0, 1) == 17);
    assert(renderer.getBrightnessPixel(0, 14) == 238);
    assert(renderer.getBrightnessPixel(0, 15) == 255);
    assert(renderer.getBrightnessPixel(0, 16) == 0);

    std::cout << "Test 4 passed\n";
}

// 5. Strip independence
void testStripIndependence() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    renderer.drawWave(2);
    renderer.shift();

    for (std::size_t s = 0; s < STRIP_COUNT; s++) {
        for (std::size_t i = 0; i < STRIP_SIZE; i++) {
            if (s == 2 && i >= 1 && i <= 15) {
                assert(renderer.getBrightnessPixel(s, i)
                       == 17 * i);
            } else {
                assert(renderer.getBrightnessPixel(s, i) == 0);
            }
        }
    }

    std::cout << "Test 5 passed\n";
}

// 6. Wave overlapping
void testOverlap() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    renderer.drawWave(0);
    renderer.shift();
    renderer.drawWave(0);

    assert(renderer.getBrightnessPixel(0, 0) == 17);
    assert(renderer.getBrightnessPixel(0, 1) == 51);
    assert(renderer.getBrightnessPixel(0, 2) == 85);
    assert(renderer.getBrightnessPixel(0, 15) == 255);

    std::cout << "Test 6 passed\n";
}

// 7. Brightness saturation
void testSaturation() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    renderer.drawWave(0);
    renderer.drawWave(0);

    assert(renderer.getBrightnessPixel(0, 0) == 34);
    assert(renderer.getBrightnessPixel(0, 6) == 238);
    assert(renderer.getBrightnessPixel(0, 7) == 255);
    assert(renderer.getBrightnessPixel(0, 14) == 255);

    std::cout << "Test 7 passed\n";
}

// 8. Circular buffer movement
void testCircularMovement() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    renderer.drawWave(0);

    for (std::size_t step = 0; step <= STRIP_SIZE; step++) {
        for (std::size_t i = 0; i < STRIP_SIZE; i++) {

            unsigned int expected = 0;

            if (i >= step && i - step < WAVE_LEN) {
                expected = 17 * (i - step + 1);
            }

            assert(renderer.getBrightnessPixel(0, i)
                   == expected);
        }

        renderer.shift();
    }

    std::cout << "Test 8 passed\n";
}

// 9. Complete wave disappearance
void testDisappearance() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    renderer.drawWave(0);

    for (std::size_t i = 0; i < 63; i++) {
        renderer.shift();
    }

    assert(renderer.getBrightnessPixel(0, 63) == 17);

    renderer.shift();
    checkEmpty(renderer);

    // Additional shifts must be safe
    for (std::size_t i = 0; i < 100; i++) {
        renderer.shift();
    }

    checkEmpty(renderer);

    // Restart after inactivity
    renderer.drawWave(5);

    assert(renderer.getBrightnessPixel(5, 14) == 255);

    std::cout << "Test 9 passed\n";
}

// 10. Remaining steps extension
void testRemainingSteps() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    renderer.drawWave(0);

    for (std::size_t i = 0; i < 60; i++) {
        renderer.shift();
    }

    renderer.drawWave(5);

    for (std::size_t i = 0; i < 10; i++) {
        renderer.shift();
    }

    assert(renderer.getBrightnessPixel(0, 63) == 0);
    assert(renderer.getBrightnessPixel(5, 24) == 255);

    for (std::size_t i = 0; i < 54; i++) {
        renderer.shift();
    }

    checkEmpty(renderer);

    std::cout << "Test 10 passed\n";
}

// 11. Invalid indices
void testInvalidIndices() {
    WaveRenderer renderer(LED_COUNT, config, STRIP_COUNT);

    bool caught = false;

    try {
        renderer.getBrightnessPixel(6, 0);
    } catch (const std::out_of_range&) {
        caught = true;
    }

    assert(caught);
    caught = false;

    try {
        renderer.getBrightnessPixel(0, 64);
    } catch (const std::out_of_range&) {
        caught = true;
    }

    assert(caught);
    caught = false;

    try {
        renderer.drawWave(6);
    } catch (const std::out_of_range&) {
        caught = true;
    }

    assert(caught);

    checkEmpty(renderer);

    std::cout << "Test 11 passed\n";
}

// 12. Invalid configuration
void testInvalidConfig() {
    auto checkInvalid = [](std::size_t leds,
                           WaveConfig cfg,
                           std::size_t strips) {
        bool caught = false;

        try {
            WaveRenderer renderer(leds, cfg, strips);
        } catch (const std::invalid_argument&) {
            caught = true;
        }

        assert(caught);
    };

    checkInvalid(0, config, 6);
    checkInvalid(50, WaveConfig{255, 0}, 6);
    checkInvalid(50, WaveConfig{255, 51}, 6);
    checkInvalid(50, config, 0);

    std::cout << "Test 12 passed\n";
}

int main() {
    testInitialState();
    testOffset();
    testWaveProfile();
    testShift();
    testStripIndependence();
    testOverlap();
    testSaturation();
    testCircularMovement();
    testDisappearance();
    testRemainingSteps();
    testInvalidIndices();
    testInvalidConfig();

    std::cout << "\nALL 12 TESTS PASSED!\n";

    return 0;
}

int main() {
    testWaveBuffer();
    return 0;
}