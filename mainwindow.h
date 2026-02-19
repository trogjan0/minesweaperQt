#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QGridLayout>
#include <QLabel>
#include <QComboBox>
#include <vector>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private:
    struct Cell {
        bool isMine = false;
        bool revealed = false;
        bool flagged = false;
        int neighborMines = 0;
        QPushButton* button = nullptr;
    };

    int rows = 10;
    int cols = 10;
    int mines = 15;
    int minesLeft = 15;

    std::vector<std::vector<Cell>> board;

    QWidget* centralWidget;
    QGridLayout* grid;
    QLabel* mineCounter;
    QComboBox* difficultyBox;

    void setupUI();
    void newGame(int r, int c, int m);

    void initBoard();
    void placeMines();
    void calculateNumbers();
    void revealCell(int row, int col);
    void checkWin();
    void gameOver();
    void updateMineCounter();
};

