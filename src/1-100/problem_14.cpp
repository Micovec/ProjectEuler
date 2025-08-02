#include <iostream>

std::size_t sequence_chain_length(std::size_t starting_number);

int main() {
    std::size_t number_with_longest_chain = 0;
    std::size_t max_chain_length = 0;

    for (std::size_t number = 999999; number > 0; --number) {
        std::size_t chain_length = sequence_chain_length(number);
        
        if (chain_length > max_chain_length) {
            max_chain_length = chain_length;
            number_with_longest_chain = number;
        }
    }

    std::cout << "Number under one mil that produces the longest chain: " << number_with_longest_chain << ", with length: " << max_chain_length << std::endl;

    return 0;
}

std::size_t sequence_chain_length(std::size_t starting_number) {
    if (starting_number == 1)
        return 1;

    if (starting_number % 2 == 0)
        return sequence_chain_length(starting_number / 2) + 1;

    return sequence_chain_length(3 * starting_number + 1) + 1;
}
