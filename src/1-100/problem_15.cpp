#include <iostream>

const unsigned short GRID_SIZE = 20+1;

int main() {
    std::size_t board[GRID_SIZE][GRID_SIZE];

    // Set left column and top row to ones
    for (std::size_t i = 0; i < GRID_SIZE; ++i) {
        board[i][0] = 1;
        board[0][i] = 1;
    }

    // Set zeros in board
    for (std::size_t x = 1; x < GRID_SIZE; ++x) {
        for (std::size_t y = 1; y < GRID_SIZE; ++y) {
            board[x][y] = 0;
        }
    }

    for (std::size_t x = 1; x < GRID_SIZE; ++x) {
        for (std::size_t y = 1; y < GRID_SIZE; ++y) {
            board[x][y] = board[x - 1][y] + board[x][y - 1];
        }
    }

    std::cout << "Total routes in " << GRID_SIZE << "x" << GRID_SIZE << ": " << board[GRID_SIZE - 1][GRID_SIZE - 1] << std::endl;

    return 0;
}
