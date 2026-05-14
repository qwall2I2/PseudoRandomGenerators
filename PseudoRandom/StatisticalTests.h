#pragma once
#include <chrono>
#include <boost/math/distributions/chi_squared.hpp>
#include <boost/math/special_functions/gamma.hpp>
#include "testPRNG.h"

class StatisticalTests
{
private:
public:
    static double mean(const vector<unsigned long long> seq, size_t size) {
        // так как нумерация начинается с 0
        size++;
        vector<int> counts(size, 0);
        size_t seq_size = seq.size();
        for (size_t i = 0; i < seq_size; i++) {
            unsigned long long num = seq[i];
            // значение на i-ой позиции массива - количество повторения чисела = i в последовательности seq
            counts[num]++;
        }
        double multi_sum = 0;
        double povt_sum = 0;
        for (size_t i = 0; i < size; i++) {
            if (counts[i] != 0) {
                // i - значение числа, counts[i] - сколько раз оно повторяется
                multi_sum += i * counts[i];
                povt_sum += counts[i];
            }
        }
        if (povt_sum != 0) return multi_sum / povt_sum;
        return 0;
    }
    static double variance(const vector<unsigned long long> seq, double mean, size_t size) {
        // так как нумерация начинается с 0
        size++;
        vector<int> counts(size, 0);
        size_t seq_size = seq.size();
        for (size_t i = 0; i < seq_size; i++) {
            unsigned long long num = seq[i];
            counts[num]++;
        }
        double multi_sum = 0;
        double povt_sum = 0;
        for (size_t i = 0; i < size; i++) {
            if (counts[i] != 0) {
                multi_sum += counts[i] * (i - mean) * (i - mean);
                povt_sum += counts[i];
            }
        }
        if (povt_sum != 0) return multi_sum / povt_sum;
        return 0;
    }
    static double get_generate_time(testPRNG PRNG, string name, unsigned long long count) {
        auto start = std::chrono::high_resolution_clock::now();
        PRNG.generate(name, count);
        auto end = std::chrono::high_resolution_clock::now();
        chrono::duration<double> duration = end - start;
        return duration.count();
    }
    static void calculate_chi_square(const vector<double>& observed,
        const vector<double>& expected,
        double& chi_square,
        double& p_value) {
        // Проверка на одинаковый размер массивов
        if (observed.size() != expected.size()) {
            throw std::invalid_argument("Observed and expected arrays must have same size");
        }
        // Вычисление хи квадрат статистики
        chi_square = 0.0;
        unsigned long long size = observed.size();
        for (size_t i = 0; i < observed.size(); ++i) {
            double diff = observed[i] - expected[i];
            chi_square += (diff * diff) / expected[i];
        }

        // Вычисление p-value
        size_t degrees_of_freedom = observed.size() - 1; // Степени свободы
        boost::math::chi_squared_distribution<double> dist(degrees_of_freedom);
        p_value = 1.0 - boost::math::cdf(dist, chi_square);
    }
    static void chi_square(const vector<unsigned long long>& seq, int max, double& ch_sq, double& p_value) {
        int size = seq.size();
        max++;
        vector<double> observed(max, 0);
        vector<double> expected(max, (double)size / (double)max);
        for (int i = 0; i < size; i++) {
            observed[seq[i]]++;
        }
        calculate_chi_square(observed, expected, ch_sq, p_value);
    }
    static void start_tests(unsigned long long seed, size_t max, unsigned long long cnt, vector<string>& names, vector<vector<double>>& tests_results) {
        unsigned long long start_seed = seed;
        names = { "LCG", "MT", "Xor", "PLCG" };
        testPRNG test(seed, max);
        for (string name : names) {
            vector<unsigned long long> seq = test.generate(name, cnt);
            double MX = mean(seq, max);
            double DX = variance(seq, MX, max);
            double X2 = 0;
            double p_value = 0;
            chi_square(seq, max, X2, p_value);
            double time = get_generate_time(test, name, cnt);
            tests_results.push_back({ MX, DX, X2, p_value, time });
            test = testPRNG(start_seed, max);
        }
    }
};

