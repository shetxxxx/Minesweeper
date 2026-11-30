#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include "Board.h"

void setCursorPosition(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

int main() {
    srand(time(0));
    Board board;

    int cursorX = 0, cursorY = 0;
    int armor = 2;    // Бронежилет (2 жизни)
    int scanners = 2; // НОВОЕ: 2 заряда тактического сканера
    bool running = true;
    bool victory = false;

    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info = { 100, FALSE };
    SetConsoleCursorInfo(consoleHandle, &info);

    long long t1 = time(0);
    while (running) {
        setCursorPosition(0, 0);
        std::cout << "=== SAPER: SPECNAZ EDITION ===\n";
        std::cout << "Armor (Lives): " << armor << " | Scanners (R): " << scanners << "   \n\n";

        for (int y = 0; y < board.getSize(); y++) {
            for (int x = 0; x < board.getSize(); x++) {
                if (x == cursorX && y == cursorY) {
                    std::cout << "[" << board.getVisibleCell(x, y) << "]";
                }
                else {
                    std::cout << " " << board.getVisibleCell(x, y) << " ";
                }
            }
            std::cout << "\n";
        }
        std::cout << "\nControls: Arrows/WASD - Move | Space - Open | F - Flag | R - Scan 3x3 | ESC - Exit\n";

        if (board.isWin()) {
            victory = true;
            running = false;
            continue;
        }

        int key = _getch();
        if (key == 224 || key == 0) {
            key = _getch();
            if (key == 72 && cursorY > 0) cursorY--;
            if (key == 80 && cursorY < board.getSize() - 1) cursorY++;
            if (key == 75 && cursorX > 0) cursorX--;
            if (key == 77 && cursorX < board.getSize() - 1) cursorX++;
        }
        else {
            if ((key == 'w' || key == 'W') && cursorY > 0) cursorY--;
            if ((key == 's' || key == 'S') && cursorY < board.getSize() - 1) cursorY++;
            if ((key == 'a' || key == 'A') && cursorX > 0) cursorX--;
            if ((key == 'd' || key == 'D') && cursorX < board.getSize() - 1) cursorX++;

            if (key == 32 || key == 13) {
                bool safe = board.openCell(cursorX, cursorY);
                if (!safe) {
                    armor--;
                    if (armor <= 0) {
                        running = false;
                    }
                }
            }

            if (key == 'f' || key == 'F') {
                board.toggleFlag(cursorX, cursorY);
            }

            // НОВОЕ: Активация сканера на клавишу R
            if ((key == 'r' || key == 'R') && scanners > 0) {
                board.useScanner(cursorX, cursorY);
                scanners--;
            }

            if (key == 27) running = false;
        }
    }
    long long t2 = time(0);
    std::cout << "Time: " << t2 - t1 << " sec\n";
    setCursorPosition(0, 16);
    if (victory) {
        std::cout << ">>> CONGRATULATIONS! YOU CLEARED THE MINEFIELD! <<<\n";
    }
    else if (armor <= 0) {
        std::cout << ">>> GAME OVER! YOUR ARMOR WAS DESTROYED! <<<\n";
    }
    else {
        std::cout << ">>> GAME EXITED <<<\n";
    }

    system("pause");
    return 0;
}
