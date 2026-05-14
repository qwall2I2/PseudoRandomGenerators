#pragma once
#include <stdexcept>

class LFSR {
private:
    unsigned long long seed;
    unsigned long long max;
    unsigned long long state;

    static constexpr unsigned long long TAP_MASK = 0xD800000000000000ULL;

public:
    LFSR(long long seed, long long max) {
        if (max <= 0) throw std::invalid_argument("Max cannot be be <= 0");
        if (seed <= 0) throw std::invalid_argument("Seed cannot be be <= 0");

        this->seed = seed;
        this->max = max;
        this->state = seed;
    }

    unsigned long long next() {
        unsigned long long lsb = state & 1;
        state >>= 1;
        if (lsb) {
            state ^= TAP_MASK;
        }
        return state % max;
    }

    void setSeed(long long newSeed) {
        if (newSeed <= 0) throw std::invalid_argument("Seed cannot be be <= 0");
        seed = newSeed;
        state = newSeed;
    }

    void setMax(long long newMax) {
        if (newMax <= 0) throw std::invalid_argument("Max cannot be <= 0");
        max = newMax;
    }

    unsigned long long getSeed() const {
        return seed;
    }

    unsigned long long getMax() const {
        return max;
    }
};