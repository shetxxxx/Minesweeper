#ifndef BOARD_H
#define BOARD_H

class Board {
private:
    static const int SIZE = 10;
    static const int MINES_COUNT = 12;
    char hiddenMap[SIZE][SIZE];
    char visibleMap[SIZE][SIZE];

public:
    Board();
    void placeMines(int count);
    void calculateNumbers();
    bool openCell(int x, int y);
    void toggleFlag(int x, int y);  // НОВОЕ: поставить/убрать флажок 'F'
    bool isWin() const;             // НОВОЕ: проверка на победу

    char getVisibleCell(int x, int y) const;
    int getSize() const { return SIZE; }
};

#endif
