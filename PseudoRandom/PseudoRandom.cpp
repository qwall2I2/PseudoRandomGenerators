#include "StatisticalTests.h"

template <typename T>
ostream& operator<<(ostream& os, const vector<T>& vec);
void print_results(unsigned long long, unsigned long long, unsigned long long);

int main() {
    setlocale(LC_ALL, "ru");
    unsigned long long seed = 1;
    unsigned long long max = 54321;
    unsigned long long count = 100000;
    print_results(seed, max, count);
    return 0;
}

template <typename T>
ostream& operator<<(ostream& os, const vector<T>& vec) {
    for (const auto& elem : vec) {
        os << elem << " ";
    }
    return os;
}

void print_results(unsigned long long seed, unsigned long long max, unsigned long long count) {
    cout << "Name" << '\t' << '|' << '\t' << "MX" << '\t' << '|' << '\t' << "DX" << '\t' << '|' << '\t' << "X2" << '\t' << '|' << '\t' << "P-value" << '\t' << '|' << '\t' << "Time\n";
    cout << "---------------------------------------------------------------------------------------------------\n";
    vector<string> names(0);
    vector<vector<double>> tests_results(0);
    StatisticalTests::start_tests(seed, max, count, names, tests_results);
    for (int i = 0; i < names.size(); i++) {
        cout << names[i] << '\t' << '|' << '\t' << tests_results[i][0] << '\t' <<  '|' << '\t' << tests_results[i][1] << '\t' << '|' << '\t' << tests_results[i][2] << '\t' << '|' << '\t' << tests_results[i][3] << '\t' << '|' << '\t' << tests_results[i][4] << '\n';
        cout << "---------------------------------------------------------------------------------------------------\n";
    }
}