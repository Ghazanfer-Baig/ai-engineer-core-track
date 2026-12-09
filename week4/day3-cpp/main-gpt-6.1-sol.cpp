#include <chrono>
#include <cstdint>
#include <cstdio>

#if defined(__AVX__)
#include <immintrin.h>
#endif

static double calculate() {
    constexpr std::uint32_t iterations = 200000000;
    double result = 1.0;

#if defined(__AVX__)
    const __m256d one = _mm256_set1_pd(1.0);
    const __m256d step = _mm256_set1_pd(32.0);

    __m256d d0 = _mm256_setr_pd(3.0, 5.0, 7.0, 9.0);
    __m256d d1 = _mm256_setr_pd(11.0, 13.0, 15.0, 17.0);
    __m256d d2 = _mm256_setr_pd(19.0, 21.0, 23.0, 25.0);
    __m256d d3 = _mm256_setr_pd(27.0, 29.0, 31.0, 33.0);

    alignas(32) double terms[16];

    for (std::uint32_t i = 0; i < iterations / 8; ++i) {
        _mm256_store_pd(terms,      _mm256_div_pd(one, d0));
        _mm256_store_pd(terms + 4,  _mm256_div_pd(one, d1));
        _mm256_store_pd(terms + 8,  _mm256_div_pd(one, d2));
        _mm256_store_pd(terms + 12, _mm256_div_pd(one, d3));

        d0 = _mm256_add_pd(d0, step);
        d1 = _mm256_add_pd(d1, step);
        d2 = _mm256_add_pd(d2, step);
        d3 = _mm256_add_pd(d3, step);

        // Preserve Python's exact floating-point accumulation order.
        result -= terms[0];
        result += terms[1];
        result -= terms[2];
        result += terms[3];
        result -= terms[4];
        result += terms[5];
        result -= terms[6];
        result += terms[7];
        result -= terms[8];
        result += terms[9];
        result -= terms[10];
        result += terms[11];
        result -= terms[12];
        result += terms[13];
        result -= terms[14];
        result += terms[15];
    }
#else
    for (std::uint32_t i = 1; i <= iterations; ++i) {
        result -= 1.0 / static_cast<double>(4u * i - 1u);
        result += 1.0 / static_cast<double>(4u * i + 1u);
    }
#endif

    return result;
}

int main() {
    const auto start = std::chrono::steady_clock::now();
    const double result = calculate() * 4.0;
    const auto end = std::chrono::steady_clock::now();

    const double elapsed = std::chrono::duration<double>(end - start).count();

    std::printf("Result: %.12f\n", result);
    std::printf("Execution Time: %.6f seconds\n", elapsed);
    return 0;
}