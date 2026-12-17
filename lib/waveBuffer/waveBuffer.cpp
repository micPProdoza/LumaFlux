#include "waveBuffer.h"
#include <stdexcept>
#include <algorithm>

WaveBuffer::WaveBuffer(std::size_t s)
        :buffer(s % 32 == 0 ? s/32 : s/32 + 1, 0), 
         size(s), 
         head(0) {
            if (s == 0) {
                throw std::invalid_argument("devision by zero");
            }
            return;
         }

std::size_t WaveBuffer::getSize() const {
    return size;
}

WaveBuffer::BitPosition WaveBuffer::getBitPosition(std::size_t index) const {
    if (index >= size) {
        throw std::out_of_range("index out of range");
    }
    std::size_t physicalIndex = (head + index) % size;
    BitPosition position;
    position.wordIndex = physicalIndex / 32;
    position.bitIndex = physicalIndex % 32;
    return position;
}

void WaveBuffer::reset() {
    std::fill(buffer.begin(), buffer.end(), 0);
    head = 0;
}

void WaveBuffer::set(std::size_t index) {
    BitPosition position = getBitPosition(index);
    uint32_t mask = 1u << position.bitIndex;
    buffer[position.wordIndex] |= mask;
}

void WaveBuffer::clear(std::size_t index) {
    BitPosition position = getBitPosition(index);
    uint32_t mask = ~ (1u << position.bitIndex);
    buffer[position.wordIndex] &= mask;
}

bool WaveBuffer::get(std::size_t index) const {
    BitPosition position = getBitPosition(index);
    uint32_t mask = 1u << position.bitIndex;
    return buffer[position.wordIndex] & mask;
}

void WaveBuffer::spawn() {
    set(0);
}

void WaveBuffer::shift() {
    clear(size - 1);
    head = (head + size - 1) % size;
}