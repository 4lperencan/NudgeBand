#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct WavFile {
    uint32_t sampleRate = 0;
    std::vector<int16_t> samples;
};

bool loadWav(const std::string& path, WavFile& wav);
