#include <iostream>
#include <vector>

std::size_t find_sequential_prime(const std::vector<std::size_t>& primes);

int main() {
    std::vector<std::size_t> primes = { 2, 3 };

    while (primes.size() != 10001) {
        std::size_t new_prime = find_sequential_prime(primes);
        primes.push_back(new_prime);
    }

    std::cout << "10001th prime: " << primes[primes.size() - 1] << std::endl;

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
