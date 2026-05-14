#pragma once
#include <stdexcept>

class LCG {
private:
    unsigned long long seed;
    unsigned long long multiplier = 6364136223846793005;
    unsigned long long increment = 1;
    unsigned long long modulus;

public:
    LCG(long long seed,
        long long max_random)
    {
        if (seed < 0) throw std::invalid_argument("Seed cannot be < zero");
        if (max_random <= 0) throw std::invalid_argument("Max random cannot be <= zero");
        this->seed = seed;
        this->modulus = max_random + 1;
    }

    void setSeed(unsigned long long new_seed) {
        if (new_seed < 0) throw std::invalid_argument("Seed cannot be < zero");
        seed = new_seed;
    }
    void setMax(unsigned long long max_random) {
        if (max_random <= 0) throw std::invalid_argument("Max random cannot be <= zero");
        this->modulus = max_random + 1;
    }

    unsigned long long next() {
        // линейное преобразование
        seed = (static_cast<uint64_t>(multiplier) * seed + increment) % modulus;
        return seed;
    }
};