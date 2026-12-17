#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>

class WaveBuffer {
    private:

    std::vector<uint32_t> buffer;
    std::size_t size;
    std::size_t head;

    struct BitPosition {
        std::size_t wordIndex;
        std::size_t bitIndex;
    };

    void set(std::size_t index); //устанавливает бит в 1
    void clear(std::size_t index); //сбрасывает бит в 0
    BitPosition getBitPosition(std::size_t index) const;
    
    public:
    WaveBuffer(std::size_t arg);

    bool get(std::size_t index) const; //проверяет наличие головы волны в указанной позиции
    void shift(); //сдвигает все волны на одну позицию
    void spawn(); //создает волну в начальной позиции
    void reset(); //очищает буфер и обнуляет хед
    std::size_t getSize() const;
};