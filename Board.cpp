#include "Board.h"
#include <cstdlib>

Board::Board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            hiddenMap[i][j] = '0';
            visibleMap[i][j] = '#';
        }
    }
    placeMines(MINES_COUNT);
    calculateNumbers();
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
    // Не открываем, если вышли за край, клетка уже открыта или на ней стоит флаг 'F'
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || visibleMap[y][x] != '#') {
        return true;
    }

    // Если попали на мину — помечаем её как взорванную 'X' и сообщаем об уроне
    if (hiddenMap[y][x] == '*') {
        visibleMap[y][x] = 'X';
        return false;
    }

    visibleMap[y][x] = hiddenMap[y][x];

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

// НОВОЕ: Установка и снятие флажка
void Board::toggleFlag(int x, int y) {
    if (visibleMap[y][x] == '#') {
        visibleMap[y][x] = 'F';
    } else if (visibleMap[y][x] == 'F') {
        visibleMap[y][x] = '#';
    }
}

// НОВОЕ: Проверка, остались ли на поле неоткрытые безопасные клетки
bool Board::isWin() const {
    int safeClosedCells = 0;
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (hiddenMap[y][x] != '*' && (visibleMap[y][x] == '#' || visibleMap[y][x] == 'F')) {
                safeClosedCells++;
            }
        }
    }
    return safeClosedCells == 0;
}

char Board::getVisibleCell(int x, int y) const {
    return visibleMap[y][x];
}
