#include "fft.h"

#include <cmath>
#include <utility>

Fft::Fft() {
    const float pi = 3.14159265f;
    for (size_t i = 0; i < BLOCK_SIZE / 2; i++) {
        cosines[i] = std::cos(2 * pi * i / BLOCK_SIZE);
        sines[i] = std::sin(2 * pi * i / BLOCK_SIZE);
    }
}

void Fft::run(const int16_t* samples) {
    for (size_t i = 0; i < BLOCK_SIZE; i++) {
        real[i] = samples[i];
        imaginary[i] = 0;
    }

    size_t j = 0;
    for (size_t i = 1; i < BLOCK_SIZE; i++) {
        size_t bit = BLOCK_SIZE / 2;
        while (j & bit) {
            j ^= bit;
            bit /= 2;
        }
        j ^= bit;
        if (i < j) {
            std::swap(real[i], real[j]);
        }
    }

    for (size_t size = 2; size <= BLOCK_SIZE; size *= 2) {
        size_t half = size / 2;
        size_t step = BLOCK_SIZE / size;
        for (size_t start = 0; start < BLOCK_SIZE; start += size) {
            for (size_t k = 0; k < half; k++) {
                size_t a = start + k;
                size_t b = a + half;
                float c = cosines[k * step];
                float s = sines[k * step];
                float x = real[b] * c + imaginary[b] * s;
                float y = imaginary[b] * c - real[b] * s;
                real[b] = real[a] - x;
                imaginary[b] = imaginary[a] - y;
                real[a] += x;
                imaginary[a] += y;
            }
        }
    }
}

float Fft::power(size_t bin) const {
    return real[bin] * real[bin] + imaginary[bin] * imaginary[bin];
}
