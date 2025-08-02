#include <iostream>
#include <map>

const std::map<int, int> DIGIT_LETTER_COUNTS = {
    { 1, 3 },
    { 2, 3 },
    { 3, 5 },
    { 4, 4 },
    { 5, 4 },
    { 6, 3 },
    { 7, 5 },
    { 8, 5 },
    { 9, 4 },
    { 10, 3 },
    { 11, 6 },
    { 12, 6 },
    { 13, 8 },
    { 14, 8 },
    { 15, 7 },
    { 16, 7 },
    { 17, 9 },
    { 18, 8 },
    { 19, 8 },
    { 20, 6 },
    { 30, 6 },
    { 40, 5 },
    { 50, 5 },
    { 60, 5 },
    { 70, 7 },
    { 80, 6 },
    { 90, 6 },
    { 100, 7 },
    { 1000, 8 }
};

int get_letter_count(int number);

int main() {
    std::size_t sum_of_letters = 0;
    for (int i = 1; i <= 1000; ++i) {
        sum_of_letters += get_letter_count(i);
    }

    std::cout << "Total count of letters in numbers from 1 to 1000: " << sum_of_letters << std::endl;

    return 0;
}

int get_letter_count(int number) {
    int letter_count = 0;
    if (number == 1000) {
        letter_count += DIGIT_LETTER_COUNTS.at(1);
        letter_count += DIGIT_LETTER_COUNTS.at(1000);
        return letter_count;
    }

    int hundreds = number / 100;
    if (hundreds != 0) {
        letter_count += DIGIT_LETTER_COUNTS.at(hundreds);
        letter_count += DIGIT_LETTER_COUNTS.at(100);
    }

    int hundred_remainder = number % 100;
    if (hundreds != 0 && hundred_remainder != 0) {
        letter_count += 3; // = and
    }
    
    if (hundred_remainder > 20) {
        int tens = hundred_remainder / 10;
        letter_count += DIGIT_LETTER_COUNTS.at(tens * 10);
        int tens_remainder = hundred_remainder % 10;

        if (tens_remainder != 0)
            letter_count += DIGIT_LETTER_COUNTS.at(tens_remainder);
    } else if (hundred_remainder != 0) {
        letter_count += DIGIT_LETTER_COUNTS.at(hundred_remainder);
    }

    return letter_count;
}
