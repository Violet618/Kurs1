#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <windows.h>

struct Matrix {
    int rows;
    int cols;
    std::vector<std::vector<char>> grid;
};

int count_neighbors(const Matrix& m, int r, int c) {
    int neighbors = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) {
                continue;
            }

            int x = r + i;
            int y = c + j;

            if (x >= 0 && x < m.rows && y >= 0 && y < m.cols) {
                if (m.grid[x][y] == '*') {
                    neighbors++;
                }
            }
        }
    }
    return neighbors;
}

void print_grid(const Matrix& m, int generation, int alive_count) {
    std::system("cls");

    std::cout << "Поколение " << generation << " | Живых " << alive_count << "\n\n";
    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            std::cout << m.grid[i][j];
            if (j != m.cols - 1) {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}

int main() {
    std::setlocale(LC_ALL, "Russian");

    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл input.txt" << std::endl;
        return 1;
    }

    Matrix current_board;
    current_board.rows = 0;
    current_board.cols = 0;

    if (!(file >> current_board.rows >> current_board.cols)) {
        std::cerr << "Ошибка чтения размеров поля" << std::endl;
        return 1;
    }

    current_board.grid.assign(current_board.rows, std::vector<char>(current_board.cols, '-'));

    int x_coord, y_coord;
    int alive_total = 0;
    while (file >> x_coord >> y_coord) {
        if (x_coord >= 0 && x_coord < current_board.rows && y_coord >= 0 && y_coord < current_board.cols) {
            if (current_board.grid[x_coord][y_coord] == '-') {
                current_board.grid[x_coord][y_coord] = '*';
                alive_total++;
            }
        }
    }
    file.close();

    int gen_step = 1;
    print_grid(current_board, gen_step, alive_total);

    while (true) {
        if (alive_total == 0) {
            std::cout << "Игра завершена: на поле не осталось ни одной \"живой\" клетки." << std::endl;
            break;
        }

        Matrix next_board = current_board;
        int next_alive = 0;
        bool has_changes = false;

        for (int i = 0; i < current_board.rows; ++i) {
            for (int j = 0; j < current_board.cols; ++j) {
                int cnt = count_neighbors(current_board, i, j);

                if (current_board.grid[i][j] == '*') {
                    if (cnt == 2 || cnt == 3) {
                        next_board.grid[i][j] = '*';
                        next_alive++;
                    }
                    else {
                        next_board.grid[i][j] = '-';
                        has_changes = true;
                    }
                }
                else {
                    if (cnt == 3) {
                        next_board.grid[i][j] = '*';
                        next_alive++;
                        has_changes = true;
                    }
                    else {
                        next_board.grid[i][j] = '-';
                    }
                }
            }
        }

        current_board = next_board;
        alive_total = next_alive;
        gen_step++;

        Sleep(1000);

        print_grid(current_board, gen_step, alive_total);

        if (has_changes == false) {
            std::cout << "Игра завершена: сложилась стабильная конфигурация (ни одна из клеток не меняет своего состояния)." << std::endl;
            break;
        }
    }

    return 0;
}
