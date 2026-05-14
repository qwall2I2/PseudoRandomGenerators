#pragma once
#include <stdexcept>

class MidSqGen {
private:
    unsigned long long current;
    unsigned long long max_value;
    unsigned long long original_seed;

    void validate(unsigned long long seed, unsigned long long max) {
        if (max == 0) throw std::invalid_argument("Max value must be > 0");
        if (seed == 0) throw std::invalid_argument("Seed must not be 0");
    }

    unsigned digits(unsigned long long n) {
        if (n == 0) return 1;
        unsigned count = 0;
        while (n) { n /= 10; ++count; }
        return count;
    }

    unsigned long long extract_middle(unsigned long long n, unsigned d) {
        unsigned total_digits = digits(n);
        if (total_digits <= d) return n;

        unsigned drop = (total_digits - d) / 2;
        for (unsigned i = 0; i < drop; ++i) n /= 10;

        unsigned long long mod = 1;
        for (unsigned i = 0; i < d; ++i) mod *= 10;

        return n % mod;
    }

public:
    MidSqGen(unsigned long long seed, unsigned long long max_value) {
        validate(seed, max_value);
        this->current = seed;
        this->max_value = max_value;
        this->original_seed = seed;
    }

    unsigned long long next() {
        unsigned d = digits(current);
        unsigned long long squared = current * current;
        current = extract_middle(squared, d);

        if (current == 0) current = original_seed;
        return current % max_value;
    }

    void set_seed(unsigned long long seed) {
        validate(seed, max_value);
        current = seed;
        original_seed = seed;
    }

    void set_max(unsigned long long max) {
        validate(current, max);
        max_value = max;
    }

    unsigned long long get_seed() const { return current; }
    unsigned long long get_max() const { return max_value; }
};