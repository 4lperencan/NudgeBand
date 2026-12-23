#include "wav.h"

#include <fstream>

bool loadWav(const std::string& path, WavFile& wav) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return false;
    }

    uint16_t channels = 0;
    file.seekg(22);
    file.read(reinterpret_cast<char*>(&channels), sizeof(channels));

    file.seekg(24);
    file.read(reinterpret_cast<char*>(&wav.sampleRate), sizeof(wav.sampleRate));

    uint16_t bits = 0;
    file.seekg(34);
    file.read(reinterpret_cast<char*>(&bits), sizeof(bits));

    uint32_t dataSize = 0;
    file.seekg(40);
    file.read(reinterpret_cast<char*>(&dataSize), sizeof(dataSize));

    if (!file || channels != 1 || bits != 16) {
        return false;
    }

    wav.samples.resize(dataSize / sizeof(int16_t));
    file.seekg(44);
    file.read(reinterpret_cast<char*>(wav.samples.data()), dataSize);

    return static_cast<bool>(file);
}
