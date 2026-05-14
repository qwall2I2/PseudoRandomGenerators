#pragma once
#include <iostream>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <random>

class PLCG {
private:
    unsigned long long seed;
    const unsigned long long multiplier = 6364136223846793005ULL;
    const unsigned long long increment = 1442695040888963407ULL;
    unsigned long long modulus;

    std::vector<unsigned long long> shuffle_buffer;
    size_t buffer_pos;
    const size_t buffer_size = 128;

    std::random_device rd;
    std::mt19937_64 shuffle_gen;

    unsigned long long lcg_next() {
        seed = (multiplier * seed + increment);
        return seed;
    }

    void reshuffle_buffer() {
        for (auto& item : shuffle_buffer) {
            item = lcg_next();
        }
        std::shuffle(shuffle_buffer.begin(), shuffle_buffer.end(), shuffle_gen);
    }

public:
    PLCG(unsigned long long seed, unsigned long long max_random)
        : seed(seed), shuffle_gen(rd())
    {
        if (max_random == 0) throw std::invalid_argument("Max random cannot be zero");
        modulus = max_random + 1;

        shuffle_gen.seed(static_cast<unsigned long long>(seed ^ 0x123456789ABCDEFULL));

        shuffle_buffer.resize(buffer_size);
        reshuffle_buffer();
        buffer_pos = 0;
    }

    unsigned long long next() {
        unsigned long long result = shuffle_buffer[buffer_pos] % modulus;

        buffer_pos = (buffer_pos + 1) % buffer_size;

        if (buffer_pos == 0) {
            reshuffle_buffer();
        }

        return result;
    }

    void setSeed(unsigned long long new_seed) {
        seed = new_seed;
        shuffle_gen.seed(static_cast<unsigned long long>(seed ^ 0x123456789ABCDEFULL));
        reshuffle_buffer();
        buffer_pos = 0;
    }

    void setMax(unsigned long long max_random) {
        if (max_random == 0) throw std::invalid_argument("Max random cannot be zero");
        modulus = max_random + 1;
    }
};