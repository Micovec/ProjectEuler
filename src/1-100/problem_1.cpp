#include <iostream>

int main() {
    const int ceiling = 1000;

    int t = 3 * (ceiling / 3) * (1 + ceiling / 3) / 2
        + 5 * (ceiling / 5) * (1 + ceiling / 5) / 2
        - 15 * (ceiling / 15) * (1 + ceiling / 15) / 2
        - 1000;

    std::cout << "Total sum is: " << t << std::endl;
    return 0;
}
