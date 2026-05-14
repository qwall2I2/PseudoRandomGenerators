#pragma once
#include <iostream>
#include <stdexcept>
#include <vector>

class MersenneTwister {
private:
    unsigned long long N;
    unsigned long long M;
    unsigned long long MATRIX_A;
    unsigned long long UPPER_MASK;
    unsigned long long LOWER_MASK;
    unsigned long long INIT_MULTIPLIER;

    std::vector<unsigned long long> mt;
    unsigned long long index;
    unsigned long long max_value;

    void twist() {
        for (unsigned long long i = 0; i < N; i++) {
            unsigned long long x = (mt[i] & UPPER_MASK) | (mt[(i + 1) % N] & LOWER_MASK);
            unsigned long long xA = x >> 1;
            if (x % 2 != 0) {
                xA ^= MATRIX_A;
            }
            mt[i] = mt[(i + M) % N] ^ xA;
        }
        index = 0;
    }

public:
    MersenneTwister(long long seed, long long max_random) {
        N = 624;
        M = 397;
        MATRIX_A = 0x9908B0DFULL;
        UPPER_MASK = 0x80000000ULL;
        LOWER_MASK = 0x7FFFFFFFULL;
        INIT_MULTIPLIER = 6364136223846793005ULL;

        if (max_random <= 0) throw std::invalid_argument("Maximum value cannot be <= zero");
        if (seed < 0) throw std::invalid_argument("Seed value cannot be <= zero");
        max_value = max_random;
        index = N;
        mt.resize(N);
        mt[0] = seed;

        for (unsigned long long i = 1; i < N; i++) {
            mt[i] = INIT_MULTIPLIER * (mt[i - 1] ^ (mt[i - 1] >> 62)) + i;
        }
    }

    void setSeed(unsigned long long new_seed) {
        if (new_seed < 0) throw std::invalid_argument("Seed value cannot be <= zero");
        index = N;
        mt[0] = new_seed;
        for (unsigned long long i = 1; i < N; i++) {
            mt[i] = INIT_MULTIPLIER * (mt[i - 1] ^ (mt[i - 1] >> 62)) + i;
        }
    }

    void setMax(unsigned long long max_random) {
        if (max_random <= 0) throw std::invalid_argument("Maximum value cannot be <= zero");
        max_value = max_random;
    }

    unsigned long long next() {
        if (index >= N) {
            twist();
        }

        unsigned long long y = mt[index++];
        y ^= (y >> 29);
        y ^= (y << 17) & 0x71D67FFFEDA60000ULL;
        y ^= (y << 37) & 0xFFF7EEE000000000ULL;
        y ^= (y >> 43);

        return y % (max_value + 1);
    }
};