#include <iostream>
using namespace std;

// Pure raw-array direct-address constraint tables for row, col, and 3x3 box
bool isValidSudoku(char board[9][9]) {
    int rowSeen[9][9];
    int colSeen[9][9];
    int boxSeen[9][9];

    for (int i = 0; i < 9; i++) {
        for (int d = 0; d < 9; d++) {
            rowSeen[i][d] = 0;
            colSeen[i][d] = 0;
            boxSeen[i][d] = 0;
        }
    }

    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            char ch = board[r][c];
            if (ch == '.') continue;

            int d = ch - '1';
            int box = (r / 3) * 3 + (c / 3);

            if (rowSeen[r][d] || colSeen[c][d] || boxSeen[box][d]) {
                return false;
            }
            rowSeen[r][d] = 1;
            colSeen[c][d] = 1;
            boxSeen[box][d] = 1;
        }
    }
    return true;
}

int main() {
    char board[9][9] = {
        {'5','3','.','.','7','.','.','.','.'},
        {'6','.','.','1','9','5','.','.','.'},
        {'.','9','8','.','.','.','.','6','.'},
        {'8','.','.','.','6','.','.','.','3'},
        {'4','.','.','8','.','3','.','.','1'},
        {'7','.','.','.','2','.','.','.','6'},
        {'.','6','.','.','.','.','2','8','.'},
        {'.','.','.','4','1','9','.','.','5'},
        {'.','.','.','.','8','.','.','7','9'}
    };

    cout << "Valid board: " << (isValidSudoku(board) ? "true" : "false") << "\n";

    // Introduce duplicate '8' in top-left 3x3 box only (row 0, col 2 has no other '8')
    board[0][2] = '8';
    cout << "Invalid board (box-only conflict): " << (isValidSudoku(board) ? "true" : "false") << "\n";

    return 0;
}
