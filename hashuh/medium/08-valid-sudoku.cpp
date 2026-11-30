#include <iostream>
#include <vector>
using namespace std;

// Custom Separate-Chaining HashSet for composite constraint keys
class KeySet {
private:
    int cap;
    vector<vector<int>> buckets;

    int hash(int key) {
        return ((key % cap) + cap) % cap;
    }

public:
    KeySet() {
        cap = 311;
        buckets.resize(cap);
    }

    bool insert(int key) {
        int idx = hash(key);
        for (int i = 0; i < (int)buckets[idx].size(); i++) {
            if (buckets[idx][i] == key) return false;
        }
        buckets[idx].push_back(key);
        return true;
    }
};

bool isValidSudoku(vector<vector<char>>& board) {
    KeySet seen;

    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            char ch = board[r][c];
            if (ch == '.') continue;

            int d = ch - '1';
            int box = (r / 3) * 3 + (c / 3);

            int rowKey = 0 * 100 + r * 10 + d;
            int colKey = 1 * 100 + c * 10 + d;
            int boxKey = 2 * 100 + box * 10 + d;

            if (!seen.insert(rowKey) || !seen.insert(colKey) || !seen.insert(boxKey)) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    vector<vector<char>> validBoard = {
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

    cout << "Valid board: " << (isValidSudoku(validBoard) ? "true" : "false") << "\n";

    // Introduce duplicate '8' in top-left 3x3 box (also col 0)
    validBoard[0][0] = '8';
    cout << "Invalid board (box/col conflict): " << (isValidSudoku(validBoard) ? "true" : "false") << "\n";

    return 0;
}
