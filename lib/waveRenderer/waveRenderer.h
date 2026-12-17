#pragma once
#include <vector>
#include <cstdint>
#include <cstddef>
#include "waveBuffer.h"

// WaveRenderer — движок световых волн.
//
// Каждая гирлянда имеет своё кольцевое полотно.
// Все полотна используют один общий head.
//
// Волна рисуется только один раз при появлении.
// При движении волн данные не перемещаются
// и яркость повторно не рассчитывается.
//
// Наложение волн происходит при рисовании,
// путём сложения яркости с ограничением до 255.
//
// Класс не зависит от ESP32 и FastLED.
// Физическим выводом занимается LedOutput.

struct WaveConfig {
        uint8_t bright;
        std::size_t len;
    };

class WaveRenderer {
    private:
    //настройки волны
    WaveConfig config;
    //общий шаблон яркости одной волны
    std::vector<uint8_t> profile;
    //полотно яркости всех гирлянд
    std::vector<uint8_t> brightness;

    //количество гирлянд
    std::size_t stripCount;
    //размер одной карусели (реальные светодиоды + скрытые ячейки)
    std::size_t stripSize;
    //общий физический индекс логического начала всех полотен
    std::size_t head;

    //счетчик шестерни
    std::size_t remainingSteps;
    //делает хвост от головы
    void configuration();
    //логический индекс ячейки полотна в физический индекс вектора с учетом головы
    //проверка границ
    std::size_t getPhysicalIndex(std::size_t stripIndex,
                                std::size_t index
                                ) const;
    //наслаивает яркость волн, ограничивает яркость до 255
    void setPixel(std::size_t stripIndex,
                std::size_t index,
                uint8_t value);

    public:
    //создает закольцованное полотно всех гирлянд
    //выделяет память
    //формирует волны
    WaveRenderer(std::size_t ledCount, WaveConfig cfg, std::size_t stripCount);
    //проявлет волну на выбранной гирлянде и накладывает хвосты
    //считает шаги полотна
    void drawWave(std::size_t stripIndex, uint8_t bright);
    //сдвигает все полотно на одну позицию, чистит уходящие ячейкиБ дигает голову
    //не перемещает данные в памяти, при отсутствии волн ничего не делает 
    void shift();
    //возвращает яркость конкретной логической ячейки полотна
    //скрытые ячейки для постепенного выхода волны за границу
    //хвосты на физической гирлянде
    uint8_t getBrightnessPixel(std::size_t stripIndex, std::size_t index) const;
    std::size_t getOffset() const;
};