#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

struct Cell {
    bool mine = false;
    bool revealed = false;
    bool flagged = false;
    int adjacent = 0;
};

class Minesweeper {
    int rows, cols, mines;
    vector<vector<Cell>> board;
    bool firstMove = true;

    int countAdjacent(int r, int c) {
        int cnt = 0;
        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++) {
                int nr = r + dr, nc = c + dc;
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && board[nr][nc].mine)
                    cnt++;
            }
        return cnt;
    }

    void placeMines(int safeR, int safeC) {
        int placed = 0;
        while (placed < mines) {
            int r = rand() % rows;
            int c = rand() % cols;
            if (board[r][c].mine) continue;
            if (abs(r - safeR) <= 1 && abs(c - safeC) <= 1) continue;
            board[r][c].mine = true;
            placed++;
        }
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++)
                if (!board[r][c].mine)
                    board[r][c].adjacent = countAdjacent(r, c);
    }

    void reveal(int r, int c) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) return;
        if (board[r][c].revealed || board[r][c].flagged) return;
        board[r][c].revealed = true;
        if (board[r][c].adjacent == 0 && !board[r][c].mine)
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++)
                    reveal(r + dr, c + dc);
    }

public:
    Minesweeper(int r, int c, int m) : rows(r), cols(c), mines(m) {
        board.resize(rows, vector<Cell>(cols));
    }

    void print(bool showAll = false) {
        cout << "\n   ";
        for (int c = 0; c < cols; c++) cout << (c < 10 ? "  " : " ") << c;
        cout << "\n   " << string(cols * 3, '-') << "\n";
        for (int r = 0; r < rows; r++) {
            cout << (r < 10 ? " " : "") << r << " |";
            for (int c = 0; c < cols; c++) {
                if (showAll && board[r][c].mine)      cout << " * ";
                else if (board[r][c].flagged)          cout << " F ";
                else if (!board[r][c].revealed)        cout << " . ";
                else if (board[r][c].mine)             cout << " X ";
                else if (board[r][c].adjacent == 0)    cout << "   ";
                else                                   cout << " " << board[r][c].adjacent << " ";
            }
            cout << "\n";
        }
        cout << "\n";
    }

    bool step() {
        string cmd;
        int r, c;
        cout << "操作 (o r c 打开 / f r c 插旗 / u r c 取消旗): ";
        cin >> cmd >> r >> c;
        if (cin.fail() || r < 0 || r >= rows || c < 0 || c >= cols) {
            cin.clear(); cin.ignore(10000, '\n');
            cout << "无效输入\n";
            return true;
        }

        if (cmd == "f") {
            if (!board[r][c].revealed) board[r][c].flagged = !board[r][c].flagged;
            return true;
        }
        if (cmd == "u") {
            board[r][c].flagged = false;
            return true;
        }
        if (cmd != "o") { cout << "无效命令\n"; return true; }
        if (board[r][c].flagged) return true;

        if (firstMove) {
            placeMines(r, c);
            firstMove = false;
        }

        if (board[r][c].mine) return false;

        reveal(r, c);
        return true;
    }

    bool won() {
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++)
                if (!board[r][c].mine && !board[r][c].revealed)
                    return false;
        return true;
    }
};

int main() {
    srand(time(nullptr));
    int rows, cols, mines;

    cout << "=== 扫雷 ===\n";
    cout << "行数 列数 雷数: ";
    cin >> rows >> cols >> mines;
    if (mines >= rows * cols) mines = rows * cols - 1;

    Minesweeper game(rows, cols, mines);
    game.print();

    while (game.step()) {
        game.print();
        if (game.won()) {
            cout << "你赢了！\n";
            game.print(true);
            return 0;
        }
    }

    cout << "踩雷了！游戏结束。\n";
    game.print(true);
    return 0;
}
