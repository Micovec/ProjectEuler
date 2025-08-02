#include <iostream>

bool is_pythagoran(std::size_t a, std::size_t b, std::size_t c);

int main() {
    std::size_t a, b, c;
    for (a = 1; a < 1000; ++a) {
        for (b = a; b < 1000; ++b) {
            c = 1000 - a - b;
            if (c <= 0)
                break;

            if (is_pythagoran(a, b, c))
                goto break_loop;
        }
    } 

break_loop:

    std::size_t product = a * b * c;
    std::cout << "Pythagorian triangle: a=" << a << ", b=" << b << ", c=" << c << std::endl;
    std::cout << "Product: " << product << std::endl;

    return 0;
}

bool is_pythagoran(std::size_t a, std::size_t b, std::size_t c) {
    std::size_t shortest, middle, longest;
    if (a < b) {
        if (b < c) {
            shortest = a;
            middle = b;
            longest = c;
        } else {
            if (a < c) {
                shortest = a;
                middle = c;
                longest = b;
            } else {
                shortest = c;
                middle = a;
                longest = b;
            }
        }
    } else {
        if (a < c) {
            shortest = b;
            middle = a;
            longest = c;
        } else {
            if (b < c) {
                shortest = b;
                middle = c;
                longest = a;
            } else {
                shortest = c;
                middle = b;
                longest = a;
            }
        }
    }

    return shortest * shortest + middle * middle == longest * longest;
}
