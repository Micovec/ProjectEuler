#include <cstddef>
#include <iostream>
#include <ostream>

std::size_t next_even_fibbonaci(std::size_t previous, std::size_t current_even);

int main() {
    const std::size_t ceiling = 4 * 1000 * 1000;

    std::size_t previous = 1;
    std::size_t current_even = 2;

    std::size_t total_sum = 0;
    while (current_even <= ceiling) {
        total_sum += current_even;

        std::size_t next_current_even = next_even_fibbonaci(previous, current_even);
        std::size_t next_previous = next_current_even - previous - current_even;

        previous = next_previous;
        current_even = next_current_even;
    }

    std::cout << "Total sum: " << total_sum << std::endl;
    return 0;
}

std::size_t next_even_fibbonaci(std::size_t previous, std::size_t current_even) {
    return (previous + current_even) * 2 + current_even;
}

