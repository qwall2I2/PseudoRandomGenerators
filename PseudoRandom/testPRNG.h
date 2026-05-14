#pragma once
#include <map>
#include "LCG.h"
#include "MersenneTwister.h"
#include "PLCG.h"
#include "Xorshift.h"
#include "LFSR.h"
#include "ICG.h"
#include "MidSqGen.h"
using namespace std;

class testPRNG {
private:
    map<string, int> rng_names = {
        {"ICG", 1},
        {"LCG", 2},
        {"PLCG", 3},
        {"LSFR", 4},
        {"MT", 5},
        {"MidSq", 6},
        {"Xor", 7}
    };
    unsigned long long seed;
    unsigned long long max;

public:
    testPRNG(long long seed, long long max) {
        this->seed = seed;
        this->max = max;
    }
    
    vector<unsigned long long> generate(string GEN, int count)
    {
        if (count <= 0) throw::invalid_argument("count could be > 0");
        vector<unsigned long long> generatedSeq(0);
        if (GEN == "ICG") {
            ICG icg(seed, max);
            for (; count > 0; count--) {
                generatedSeq.push_back(icg.next());
            }
        }
        else if (GEN == "LCG") {
            LCG lcg(seed, max);
            for (; count > 0; count--) {
                generatedSeq.push_back(lcg.next());
            }
        }
        else if (GEN == "LFSR") {
            LFSR lfsr(seed, max);
            for (; count > 0; count--) {
                generatedSeq.push_back(lfsr.next());
            }
        }
        else if (GEN == "MT") {
            MersenneTwister mt(seed, max);
            for (; count > 0; count--) {
                generatedSeq.push_back(mt.next());
            }
        }
        else if (GEN == "MidSq") {
            MidSqGen midsq(seed, max);
            for (; count > 0; count--) {
                generatedSeq.push_back(midsq.next());
            }
        }
        else if (GEN == "PLCG") {
            PLCG plcg(seed, max);
            for (; count > 0; count--) {
                generatedSeq.push_back(plcg.next());
            }
        }
        else if (GEN == "Xor") {
            Xorshift Xor(seed, max);
            for (; count > 0; count--) {
                generatedSeq.push_back(Xor.next());
            }
        }
        return generatedSeq;
    }
};

