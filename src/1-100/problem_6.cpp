#include <iostream>

int main() {
    std::size_t sum_of_squares = 0;

    for (std::size_t number = 1; number <= 100; ++number) {
        sum_of_squares += number * number;
    }

    std::size_t sum = 100 * 101 / 2;
    std::size_t square_of_sums = sum * sum;

    std::size_t result = square_of_sums - sum_of_squares;

    std::cout << "Result: " << result << std::endl;

    return 0;
}
