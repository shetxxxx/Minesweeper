#ifndef BOARD_H
#define BOARD_H

class Board {
private:
    static const int SIZE = 10;
    char hiddenMap[SIZE][SIZE];  // Скрытая карта (мины '*' и цифры '0'-'8')
    char visibleMap[SIZE][SIZE]; // Видимая карта ('#' - закрыто, остальное - открыто)

public:
    Board();
    void placeMines(int count);
    void calculateNumbers();      // Подсчет мин вокруг каждой клетки
    bool openCell(int x, int y);  // Открыть клетку (вернет false, если наступили на мину)

    char getVisibleCell(int x, int y) const;
    int getSize() const { return SIZE; }
};

#endif