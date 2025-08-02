#include <iostream>
#include <vector>
#include <utility>

bool is_palindrom(std::size_t number);

int main() {
    std::size_t largest_palindrom = 0;
    std::pair<std::size_t, std::size_t> numbers = { 0, 0 };

    for (std::size_t number_one = 999; number_one >= 100; --number_one) {
        for (std::size_t number_two = 999; number_two >= 100; --number_two) {
            std::size_t product = number_one * number_two;

            if (is_palindrom(product)) {
                if (product > largest_palindrom) {
                    largest_palindrom = product;
                    numbers.first = number_one;
                    numbers.second = number_two;
                }

                break;
            }

            if (product < largest_palindrom) {
                break;
            }
        }
    }

    std::cout << "Result: " << numbers.first << " * " << numbers.second << " = " << largest_palindrom << std::endl;

    return 0;
}

bool is_palindrom(std::size_t number) {
    std::vector<unsigned char> digits;

    while (number != 0) {
        unsigned char digit = static_cast<unsigned char>(number % 10);
        number /= 10;

        digits.push_back(digit);
    }

    for (std::size_t index = 0; index < digits.size() / 2; ++index) {
        if (digits[index] != digits[digits.size() - 1 - index])
            return false;
    }

    return true;
}
