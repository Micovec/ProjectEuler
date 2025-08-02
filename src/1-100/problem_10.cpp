#include <iostream>
#include <vector>

int main() {
    const std::size_t ceiling = 2000000;
    std::vector<bool> sieve(ceiling + 1, true);

    std::size_t sum = 0;
    for (std::size_t index = 2; index < sieve.size(); ++index) {
        if (sieve[index])
            sum += index;
        else
            continue;

        for (std::size_t con_index = index * 2; con_index < sieve.size(); con_index += index) {
            sieve[con_index] = false;
        }
    }

    std::cout << "Total sum of primes below " << ceiling << " is: " << sum << std::endl;

    return 0;
}
