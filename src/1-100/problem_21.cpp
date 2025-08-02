#include <iostream>
#include <map>

std::size_t sumOfProperDivisors(std::size_t number) {
    std::size_t sum = 0;

    for (std::size_t divisor = 1; divisor <= number / 2; ++divisor) {
        if (number % divisor == 0)
            sum += divisor;
    }

    return sum;
}

int main() {
    // Key = number, Value = sum of divisors
    std::map<std::size_t, std::size_t> divisorMap;

    // Fill the map
    for (std::size_t number = 1; number < 10000; ++number) {
        divisorMap[number] = sumOfProperDivisors(number);
    }

    std::size_t sum = 0;
    for (const auto& [number, divisorSum] : divisorMap) {
        if (number == divisorSum)
            continue;

        auto it = divisorMap.find(divisorSum);
        if (it != divisorMap.end() && it->second == number) {
            sum += number;
        }
    }

    std::cout << "Sum: " << sum << std::endl;
    return 0;
}
