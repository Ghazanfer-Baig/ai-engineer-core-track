
#include <iostream>
#include <cmath>
#include <ctime>

double calculate(int iterations, double param1, double param2) {
    double result = 1.0;
    for (int i = 1; i <= iterations; ++i) {
        double j = i * param1 - param2;
        result -= (1 / j);
        j = i * param1 + param2;
        result += (1 / j);
    }
    return result;
}

int main() {
    int iterations = 200_000_000;
    double param1 = 4;
    double param2 = 1;

    double start_time = clock();
    double result = calculate(iterations, param1, param2);
    double end_time = clock();

    double execution_time = (end_time - start_time) * 1000.0 / CLOCKS_PER_SEC;
    std::cout << "Result: " << result << std::endl;
    std::cout << "Execution Time: " << execution_time << " milliseconds" << std::endl;

    return 0;
}
