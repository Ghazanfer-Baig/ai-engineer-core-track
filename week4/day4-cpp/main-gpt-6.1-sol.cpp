#include <chrono>
#include <cstdio>
#include <immintrin.h>

static double calculate() {
    double result = 1.0;

#if defined(__AVX512F__)
    const __m512d signs = _mm512_setr_pd(-1, 1, -1, 1, -1, 1, -1, 1);
    const __m512d step = _mm512_set1_pd(32.0);
    __m512d d0 = _mm512_setr_pd(3, 5, 7, 9, 11, 13, 15, 17);
    __m512d d1 = _mm512_setr_pd(19, 21, 23, 25, 27, 29, 31, 33);
    alignas(64) double terms[16];

    for (unsigned block = 0; block < 25000000; ++block) {
        _mm512_store_pd(terms, _mm512_div_pd(signs, d0));
        _mm512_store_pd(terms + 8, _mm512_div_pd(signs, d1));
        d0 = _mm512_add_pd(d0, step);
        d1 = _mm512_add_pd(d1, step);

        // Preserve Python's exact floating-point accumulation order.
        #pragma GCC unroll 16
        for (int k = 0; k < 16; ++k)
            result += terms[k];
    }
#elif defined(__AVX2__)
    const __m256d signs = _mm256_setr_pd(-1, 1, -1, 1);
    const __m256d step = _mm256_set1_pd(32.0);
    __m256d d0 = _mm256_setr_pd(3, 5, 7, 9);
    __m256d d1 = _mm256_setr_pd(11, 13, 15, 17);
    __m256d d2 = _mm256_setr_pd(19, 21, 23, 25);
    __m256d d3 = _mm256_setr_pd(27, 29, 31, 33);
    alignas(32) double terms[16];

    for (unsigned block = 0; block < 25000000; ++block) {
        _mm256_store_pd(terms,      _mm256_div_pd(signs, d0));
        _mm256_store_pd(terms + 4,  _mm256_div_pd(signs, d1));
        _mm256_store_pd(terms + 8,  _mm256_div_pd(signs, d2));
        _mm256_store_pd(terms + 12, _mm256_div_pd(signs, d3));
        d0 = _mm256_add_pd(d0, step);
        d1 = _mm256_add_pd(d1, step);
        d2 = _mm256_add_pd(d2, step);
        d3 = _mm256_add_pd(d3, step);

        #pragma GCC unroll 16
        for (int k = 0; k < 16; ++k)
            result += terms[k];
    }
#else
    for (unsigned i = 1; i <= 200000000; ++i) {
        result -= 1.0 / static_cast<double>(4u * i - 1u);
        result += 1.0 / static_cast<double>(4u * i + 1u);
    }
#endif

    return result * 4.0;
}

int main() {
    const auto start = std::chrono::steady_clock::now();
    const double result = calculate();
    const auto end = std::chrono::steady_clock::now();
    const double elapsed = std::chrono::duration<double>(end - start).count();

    std::printf("Result: %.12f\nExecution Time: %.6f seconds\n", result, elapsed);
    return 0;
}