#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#define sleep(x) Sleep((x) * 1000)
#define system_clear() std::system("cls")
#else
#include <unistd.h>
#define system_clear() std::system("clear")
#endif

struct Board {
    int n = 0;
    int m = 0;
    std::vector<std::vector<char>> mat;
};

int check(const Board& b, int r, int c) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;

            int x = r + i;
            int y = c + j;

            if (x >= 0 && x < b.n && y >= 0 && y < b.m) {
                if (b.mat[x][y] == '*') {
                    count++;
                }
            }
        }
    }
    return count;
}

void show(const Board& b, int step, int count) {
    system_clear();

    std::cout << "Поколение " << step << " | Живых " << count << "\n\n";
    for (int i = 0; i < b.n; ++i) {
        for (int j = 0; j < b.m; ++j) {
            std::cout << b.mat[i][j] << (j == b.m - 1 ? "" : " ");
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}

int main() {
    std::setlocale(LC_ALL, "Russian");

    std::ifstream in("input.txt");
    if (!in.is_open()) {
        std::cerr << "Не удалось открыть файл" << std::endl;
        return 1;
    }

    Board cur;
    if (!(in >> cur.n >> cur.m)) {
        return 1;
    }

    cur.mat.assign(cur.n, std::vector<char>(cur.m, '-'));

    int a, b;
    int k = 0;
    while (in >> a >> b) {
        if (a >= 0 && a < cur.n && b >= 0 && b < cur.m) {
            if (cur.mat[a][b] == '-') {
                cur.mat[a][b] = '*';
                k++;
            }
        }
    }
    in.close();

    int step = 1;
    show(cur, step, k);

    while (true) {
        if (k == 0) {
            std::cout << "Игра завершена: на поле не осталось ни одной \"живой\" клетки." << std::endl;
            break;
        }

        Board next = cur;
        int next_k = 0;
        bool flag = false;

        for (int i = 0; i < cur.n; ++i) {
            for (int j = 0; j < cur.m; ++j) {
                int res = check(cur, i, j);

                if (cur.mat[i][j] == '*') {
                    if (res == 2 || res == 3) {
                        next.mat[i][j] = '*';
                        next_k++;
                    }
                    else {
                        next.mat[i][j] = '-';
                        flag = true;
                    }
                }
                else {
                    if (res == 3) {
                        next.mat[i][j] = '*';
                        next_k++;
                        flag = true;
                    }
                    else {
                        next.mat[i][j] = '-';
                    }
                }
            }
        }

        if (!flag) {
            std::cout << "Игра завершена: сложилась стабильная конфигурация (ни одна из клеток не меняет своего состояния)." << std::endl;
            break;
        }

        cur = next;
        k = next_k;
        step++;

        sleep(1);

        show(cur, step, k);
    }

    return 0;
}
