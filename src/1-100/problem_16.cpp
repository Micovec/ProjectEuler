#include <iostream>
#include <vector>
#include <string_view>

class BigInt {
    public:
        BigInt() : digits() { }

        BigInt(std::size_t number) : digits() {
            std::size_t remainder = number;

            while (remainder > 0) {
                char digit = static_cast<char>(remainder % 10);
                remainder /= 10;
                digits.push_back(digit);
            }
        }

        BigInt(const std::string_view& number) : digits() {
            for (std::size_t i = number.size() - 1; i < number.size(); --i) {
                char digit = number[i] - 48; // 48 = 0
                digits.push_back(digit);
            }
        }

        BigInt(const std::vector<char> _digits) : digits(_digits) { }

        BigInt(const BigInt& other) : digits(other.digits) { }

        BigInt(BigInt&& other) : digits(std::move(other.digits)) { }

        BigInt& operator+=(const BigInt& other) {
            std::size_t original_size = digits.size();
            char carry = 0;
            for (std::size_t i = 0; i < other.digits.size() && i < digits.size(); ++i) {
                char result = other.digits[i] + digits[i] + carry;

                carry = result >= 10 ? 1 : 0;
                result %= 10;

                digits[i] = result;
            }

            if (other.digits.size() > digits.size()) {
                for (std::size_t i = digits.size(); i < other.digits.size(); ++i) {
                    digits.push_back(other.digits[i]);
                }
            }

            std::size_t digit_number = std::min(other.digits.size(), original_size);
            while (carry > 0) {
                if (digit_number >= digits.size()) {
                    digits.push_back(carry);
                    carry = 0;
                    break;
                }

                char current_digit = digits[digit_number];

                current_digit += carry;
                carry = current_digit >= 10 ? 1 : 0;
                digits[digit_number] = current_digit % 10;

                digit_number++;
            }

            return *this;
        }

        BigInt operator+(const BigInt& other) {
            BigInt current(*this);

            current.operator+=(other);
            return current;
        }

        BigInt& operator*=(const BigInt& other) {
            BigInt multiply_result;

            for (std::size_t index_other = 0; index_other < other.digits.size(); ++index_other) {
                std::vector<char> digit_multiply;
                for (std::size_t i = 0; i < index_other; ++i)
                    digit_multiply.push_back(0);

                char carry = 0;
                for (std::size_t index_this = 0; index_this < digits.size(); ++index_this) {
                    char result = other.digits[index_other] * digits[index_this] + carry;
                    carry = result / 10;
                    result %= 10;

                    digit_multiply.push_back(result);
                }

                if (carry != 0)
                    digit_multiply.push_back(carry);

                multiply_result += digit_multiply;
            }

            digits.swap(multiply_result.digits);

            return *this;
        }

        BigInt operator*(const BigInt& other) {
            BigInt current(*this);

            current.operator*=(other);
            return current;
        }

        BigInt& operator=(const BigInt& other) {
            if (this == &other) {
                return *this;
            }
            
            digits = other.digits;
            return *this;
        }

        BigInt& operator=(BigInt&& other) {
            digits = std::move(other.digits);

            return *this;
        }

        const std::vector<char>& getDigits() const { return digits; }

        friend std::ostream& operator<<(std::ostream& stream, const BigInt& bitInt);

    private:
        std::vector<char> digits;
};

std::ostream& operator<<(std::ostream& stream, const BigInt& bigInt) {
    for (auto it = bigInt.digits.rbegin(); it != bigInt.digits.rend(); ++it) {
        stream << static_cast<short>(*it);
    }

    return stream;
}

int main() {
    BigInt bigInt(2);

    for (std::size_t i = 0; i < 1000 - 1; ++i) {
        bigInt *= 2;
    }

    std::cout << "2^1000 = " << bigInt << std::endl;

    std::size_t digit_sum = 0;
    for (auto digit : bigInt.getDigits()) {
        digit_sum += digit;
    }

    std::cout << "Sum of digits: " << digit_sum << std::endl;

    return 0;
}
