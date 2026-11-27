#include "Board.h"
#include <cstdlib>

Board::Board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            hiddenMap[i][j] = '0';
            visibleMap[i][j] = '#';
        }
    }
    placeMines(12);
    calculateNumbers(); // Считаем цифры сразу после расстановки мин
}

void Board::placeMines(int count) {
    int placed = 0;
    while (placed < count) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (hiddenMap[y][x] != '*') {
            hiddenMap[y][x] = '*';
            placed++;
        }
    }
}

void Board::calculateNumbers() {
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (hiddenMap[y][x] == '*') continue;

            int minesCount = 0;
            // Проверяем всех 8 соседей вокруг клетки
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                        if (hiddenMap[ny][nx] == '*') {
                            minesCount++;
                        }
                    }
                }
            }
            hiddenMap[y][x] = '0' + minesCount;
        }
    }
}

bool Board::openCell(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || visibleMap[y][x] != '#') {
        return true;
    }

    visibleMap[y][x] = hiddenMap[y][x];

    if (hiddenMap[y][x] == '*') {
        return false; // Попали на мину!
    }

    // Если клетка пустая ('0') — рекурсивно открываем соседей вокруг
    if (hiddenMap[y][x] == '0') {
        visibleMap[y][x] = '.';
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dx != 0 || dy != 0) {
                    openCell(x + dx, y + dy);
                }
            }
        }
    }

    return true;
}

char Board::getVisibleCell(int x, int y) const {
    return visibleMap[y][x];
}