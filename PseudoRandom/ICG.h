#pragma once
#include <stdexcept>

class ICG {
private:
    unsigned long long seed;
    unsigned long long current;
    unsigned long long modulus;
    unsigned long long multiplier;
    unsigned long long increment;

    unsigned long long mod_inverse(unsigned long long a, unsigned long long m) {
        if (m == 1) return 1;

        unsigned long long m0 = m;
        long long y = 0, x = 1;
        unsigned long long a0 = a;

        while (a0 > 1) {
            if (m == 0) return 1;

            unsigned long long q = a0 / m;
            unsigned long long t = m;

            m = a0 % m;
            a0 = t;
            t = y;

            y = x - q * y;
            x = t;
        }

        if (x < 0) x += m0;

        return x;
    }

public:
    ICG(long long seed, long long max) {
        if (max <= 0) throw std::invalid_argument("Max must be > 0");
        if (seed <= 0) throw std::invalid_argument("Seed must be > 0");

        this->seed = seed;
        this->current = seed;
        this->modulus = max + 1;
        this->multiplier = 6364136223846793005ULL;
        this->increment = 1442695040888963407ULL;
    }

    unsigned long long next() {
        unsigned long long inv = mod_inverse(current, modulus);
        current = (multiplier * inv + increment) % modulus;
        return current;
    }

    void set_seed(long long new_seed) {
        if (new_seed <= 0) throw std::invalid_argument("Seed must be > 0");
        seed = new_seed;
        current = new_seed;
    }

    void set_modulus(long long new_max) {
        if (new_max <= 0) throw std::invalid_argument("Max must be > 0");
        modulus = new_max + 1;
    }

    unsigned long long get_seed() const { return seed; }
    unsigned long long get_modulus() const { return modulus; }
};