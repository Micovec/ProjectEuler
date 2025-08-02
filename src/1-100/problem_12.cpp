#include <iostream>
#include <cmath>
#include <iomanip>

// Method for testing if number is triangle.
bool is_true_triangle_number(std::size_t number);

// Method for testing if a number is triangle number by approximation. 
// It is significantly faster than manual testing for triangle number using sums but
// not as accurate.
bool is_triangle_number(std::size_t number);

int main() {
    const std::size_t array_size = 100000000; // Number trial by mistake. If the number was too low i increased it
    int *array = new int[array_size];

    for (std::size_t index = 0; index < array_size; ++index) {
        array[index] = 0;
    }

    int triangle_number = 0;
    for (std::size_t index = 2; index < array_size; ++index) {
        for (std::size_t number = index; number < array_size; number += index) {
            array[number] += 1;
            
            if (array[number] >= 500) {
                if (is_triangle_number(number)) {
                    triangle_number = number;
                    goto break_loop;
                } else {
                    array[number] = std::numeric_limits<int>::min();
                }
            }
        }
    }

break_loop:
    std::cout << "Triangle number with over 500 divisors: " << triangle_number << std::endl;

    delete[] array;
    return 0;
}

bool is_true_triangle_number(std::size_t number) {
    std::size_t sum = 0;
    for (std::size_t i = 1; sum < number; ++i) {
        sum += i;
    }

    return sum == number;
}

bool is_triangle_number(std::size_t number) {
    // We use equation for a sum of arithmetic sequence.
    // Since we know the result of the sum (parameter 'number') we make some
    // changes to the equation and try to figure out if the quadratic equation
    // has an integer root (n^2 + n - sum = 0). This is done by approximation since type double
    // has finite number of decimal points and a decimal error could happen.

    double discriminant_rooted = std::sqrt(1 + 4 * number * 2);
    double max_sum_positive = (-1 + discriminant_rooted) / 2;

    double negative_deviation = max_sum_positive - std::floor(max_sum_positive);
    double positive_deviation = max_sum_positive - std::ceil(max_sum_positive);
    
    const double max_deviation = 0.05;
    if (std::abs(negative_deviation) <= max_deviation && is_true_triangle_number(number)) {
        return true;
    }

    if (std::abs(positive_deviation) <= max_deviation && is_true_triangle_number(number)) {
        return true;
    }

    return false;
}
