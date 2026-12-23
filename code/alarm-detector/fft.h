#pragma once

#include <cstddef>
#include <cstdint>

const size_t BLOCK_SIZE = 512;

class Fft {
public:
    Fft();
    void run(const int16_t* samples);
    float power(size_t bin) const;

private:
    float cosines[BLOCK_SIZE / 2];
    float sines[BLOCK_SIZE / 2];
    float real[BLOCK_SIZE];
    float imaginary[BLOCK_SIZE];
};
