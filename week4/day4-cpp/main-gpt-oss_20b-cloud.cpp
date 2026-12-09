
#include <bits/stdc++.h>
using namespace std;

inline double fast_calc(long long iterations, double p1, double p2) {
    double result = 1.0;
    for (long long i = 1; i <= iterations; ++i) {
        double j = i * p1 - p2;
        result -= 1.0 / j;
        j = i * p1 + p2;
        result += 1.0 / j;
    }
    return result;
}

int main() {
    const long long N = 200'000'000;
    const double p1 = 4.0, p2 = 1.0;

    auto start = chrono::high_resolution_clock::now();
    double res = fast_calc(N, p1, p2) * 4.0;
    auto end = chrono::high_resolution_clock::now();

    double sec = chrono::duration_cast<chrono::duration<double>>(end - start).count();

    printf("Result: %.12f\n", res);
    printf("Execution Time: %.6f seconds\n", sec);
    return 0;
}
