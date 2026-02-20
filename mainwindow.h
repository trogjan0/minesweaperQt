#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QGridLayout>
#include <QLabel>
#include <QComboBox>
#include <QActionGroup>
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

    int rows = 9;
    int cols = 9;
    int mines = 10;
    int minesLeft = 10;

    std::vector<std::vector<Cell>> board;

    QWidget* centralWidget;
    QGridLayout* grid;
    QLabel* mineCounter;
    QPushButton* restartButton;

    QAction* beginnerAction;
    QAction* intermediateAction;
    QAction* expertAction;

    void setupUI();
    void createMenu();
    void newGame(int r, int c, int m);

    void initBoard();
    void placeMines();
    void calculateNumbers();
    void revealCell(int row, int col);
    void checkWin();
    void gameOver();
    void updateMineCounter();
};

