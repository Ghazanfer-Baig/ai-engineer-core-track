
#include <iostream>
#include <iomanip>
#include <chrono>
#include <immintrin.h>

int main() {
    const int iterations = 200000000;
    auto start = std::chrono::steady_clock::now();

    double result = 1.0;

#if defined(__AVX2__)
    const __m256d one = _mm256_set1_pd(1.0);
    alignas(32) double vals[8];
    int i = 1;
    const int blocks = iterations / 4;
    for (int block = 0; block < blocks; ++block) {
        int base = 4 * i - 1;
        __m256d d0 = _mm256_set_pd(
            static_cast<double>(base + 6),
            static_cast<double>(base + 4),
            static_cast<double>(base + 2),
            static_cast<double>(base));
        __m256d d1 = _mm256_set_pd(
            static_cast<double>(base + 14),
            static_cast<double>(base + 12),
            static_cast<double>(base + 10),
            static_cast<double>(base + 8));
        __m256d r0 = _mm256_div_pd(one, d0);
        __m256d r1 = _mm256_div_pd(one, d1);
        _mm256_store_pd(vals, r0);
        _mm256_store_pd(vals + 4, r1);
        result -= vals[0];
        result += vals[1];
        result -= vals[2];
        result += vals[3];
        result -= vals[4];
        result += vals[5];
        result -= vals[6];
        result += vals[7];
        i += 4;
    }
#else
    for (int i = 1; i <= iterations; ++i) {
        int base = i << 2;
        result -= 1.0 / static_cast<double>(base - 1);
        result += 1.0 / static_cast<double>(base + 1);
    }
#endif

    result *= 4.0;
    auto end = std::chrono::steady_clock::now();
    double elapsed = std::chrono::duration<double>(end - start).count();

    std::cout << std::fixed;
    std::cout << "Result: " << std::setprecision(12) << result << "\n";
    std::cout << "Execution Time: " << std::setprecision(6) << elapsed << " seconds\n";

    return 0;
}
