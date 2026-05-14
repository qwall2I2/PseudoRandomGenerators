#pragma once
#include <stdexcept>

class Xorshift {
private:
    unsigned long long max;
    unsigned long long state;

    // оптимальные параметры для 64-битного Xorshift
    unsigned long long a = 13;
    unsigned long long b = 7;
    unsigned long long c = 17;

public:
    Xorshift(long long seed, long long max) {
        if (seed <= 0) throw std::invalid_argument("Seed cannot be <= 0");
        if (max <= 0) throw std::invalid_argument("Max cannot be <= 0");
        this->max = max;
        this->state = seed;
    }

    unsigned long long next() {
        state ^= state >> a;
        state ^= state << b;
        state ^= state >> c;
        return ((state >> 32) * max) >> 32;
    }

    void setSeed(unsigned long long newSeed) {
        if (newSeed <= 0) throw std::invalid_argument("Seed cannot be <= 0");
        state = newSeed;
    }

    void setMax(long long newMax) {
        if (newMax <= 0) throw std::invalid_argument("Max cannot be <= 0");
        max = newMax;
    }

    unsigned long long getSeed() const { return state; }
    unsigned long long getMax() const { return max; }
};