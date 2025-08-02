#include <cstddef>
#include <iostream>
#include <vector>

std::size_t find_sequential_prime(const std::vector<std::size_t>& primes);

int main() {
    std::vector<std::size_t> primes = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71 };

    std::size_t number = 600851475143;

    std::size_t position = 0;
    while (number != 1) {
        if (number % primes[position] == 0) {
            number /= primes[position];
        } else {
            position++;
            
            if (position == primes.size()) {
                std::size_t new_prime = find_sequential_prime(primes);
                primes.push_back(new_prime);
            }
        }
    }

    std::cout << "Largest prime factor: " << primes[position] << std::endl;

    return 0;
}

std::size_t find_sequential_prime(const std::vector<std::size_t>& primes) {
    std::size_t potentional_prime = primes[primes.size() - 1] + 2;

    loop:
    for (std::size_t index = 0; index <= primes.size() / 2; ++index) {
        std::size_t prime = primes[index];

        if (potentional_prime % prime == 0) {
            potentional_prime += 2;
            goto loop;
        }
    }

    return potentional_prime;
}
