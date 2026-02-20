#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QMenuBar>
#include <random>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(700, 750);
    createMenu();
    setupUI();
    newGame(9, 9, 10);
}

void MainWindow::createMenu()
{
    QMenu* gameMenu = menuBar()->addMenu("Игра");

    beginnerAction = new QAction("Новичок (9x9, 10)", this);
    intermediateAction = new QAction("Средний (16x16, 40)", this);
    expertAction = new QAction("Эксперт (16x30, 99)", this);

    beginnerAction->setCheckable(true);
    intermediateAction->setCheckable(true);
    expertAction->setCheckable(true);

    QActionGroup* group = new QActionGroup(this);
    group->addAction(beginnerAction);
    group->addAction(intermediateAction);
    group->addAction(expertAction);

    beginnerAction->setChecked(true);

    gameMenu->addAction(beginnerAction);
    gameMenu->addAction(intermediateAction);
    gameMenu->addAction(expertAction);

    connect(beginnerAction, &QAction::triggered,
            this, [=]() { newGame(9, 9, 10); });

    connect(intermediateAction, &QAction::triggered,
            this, [=]() { newGame(16, 16, 40); });

    connect(expertAction, &QAction::triggered,
            this, [=]() { newGame(16, 30, 99); });
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    QHBoxLayout* topBar = new QHBoxLayout();

    mineCounter = new QLabel("Мины: 10");
    restartButton = new QPushButton("🔄 Рестарт");

    topBar->addWidget(mineCounter);
    topBar->addStretch();
    topBar->addWidget(restartButton);

    grid = new QGridLayout();

    mainLayout->addLayout(topBar);
    mainLayout->addLayout(grid);

    connect(restartButton, &QPushButton::clicked,
            this, [=]() { newGame(rows, cols, mines); });
}

void MainWindow::newGame(int r, int c, int m)
{
    rows = r;
    cols = c;
    mines = m;
    minesLeft = m;

    QLayoutItem* item;
    while ((item = grid->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    board.clear();
    board.resize(rows, std::vector<Cell>(cols));

    updateMineCounter();
    initBoard();
    placeMines();
    calculateNumbers();
}

void MainWindow::updateMineCounter()
{
    mineCounter->setText("Мины: " + QString::number(minesLeft));
}

void MainWindow::initBoard()
{
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {

            QPushButton* btn = new QPushButton(this);
            btn->setFixedSize(30, 30);

            board[r][c].button = btn;
            grid->addWidget(btn, r, c);

            connect(btn, &QPushButton::clicked, this, [=]() {
                if (!board[r][c].flagged)
                    revealCell(r, c);
            });

            btn->setContextMenuPolicy(Qt::CustomContextMenu);

            connect(btn, &QPushButton::customContextMenuRequested,
                    this, [=]() {

                Cell &cell = board[r][c];

                if (cell.revealed)
                    return;

                cell.flagged = !cell.flagged;

                if (cell.flagged) {
                    btn->setText("🚩");
                    minesLeft--;
                } else {
                    btn->setText("");
                    minesLeft++;
                }

                updateMineCounter();
            });
        }
    }
}

void MainWindow::placeMines()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distRow(0, rows - 1);
    std::uniform_int_distribution<> distCol(0, cols - 1);

    int placed = 0;
    while (placed < mines) {
        int r = distRow(gen);
        int c = distCol(gen);

        if (!board[r][c].isMine) {
            board[r][c].isMine = true;
            placed++;
        }
    }
}

void MainWindow::calculateNumbers()
{
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {

            if (board[r][c].isMine)
                continue;

            int count = 0;

            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc) {
                    int nr = r + dr;
                    int nc = c + dc;

                    if (nr >= 0 && nr < rows &&
                        nc >= 0 && nc < cols &&
                        board[nr][nc].isMine)
                        count++;
                }

            board[r][c].neighborMines = count;
        }
    }
}

void MainWindow::revealCell(int row, int col)
{
    Cell &cell = board[row][col];

    if (cell.revealed || cell.flagged)
        return;

    cell.revealed = true;
    cell.button->setEnabled(false);

    if (cell.isMine) {
        cell.button->setText("💣");
        gameOver();
        return;
    }

    if (cell.neighborMines > 0) {
        cell.button->setText(QString::number(cell.neighborMines));
    } else {
        for (int dr = -1; dr <= 1; ++dr)
            for (int dc = -1; dc <= 1; ++dc) {
                int nr = row + dr;
                int nc = col + dc;

                if (nr >= 0 && nr < rows &&
                    nc >= 0 && nc < cols)
                    revealCell(nr, nc);
            }
    }

    checkWin();
}

void MainWindow::checkWin()
{
    int unrevealed = 0;

    for (auto &row : board)
        for (auto &cell : row)
            if (!cell.revealed)
                unrevealed++;

    if (unrevealed == mines) {
        QMessageBox::information(this, "Победа", "Поле разминировано!");
    }
}

void MainWindow::gameOver()
{
    for (auto &row : board)
        for (auto &cell : row)
            if (cell.isMine)
                cell.button->setText("💣");

    QMessageBox::critical(this, "Game Over", "Ты подорвался 💥");
}

