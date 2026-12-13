#include <iostream>
#include <vector>
using namespace std;

class Solution {
private:
    bool rows[9][9] = {false};
    bool cols[9][9] = {false};
    bool boxes[9][9] = {false};

    bool backtrack(vector<vector<char>>& board, int cell) {
        // Base case: all 81 cells processed
        if (cell == 81) return true;

        int r = cell / 9;
        int c = cell % 9;

        // Skip pre-filled cells
        if (board[r][c] != '.') {
            return backtrack(board, cell + 1);
        }

        int boxIndex = (r / 3) * 3 + (c / 3);

        // Try digits '1' through '9' (indices 0 through 8)
        for (int num = 0; num < 9; ++num) {
            if (!rows[r][num] && !cols[c][num] && !boxes[boxIndex][num]) {
                // Place digit and mark as used
                board[r][c] = num + '1';
                rows[r][num] = cols[c][num] = boxes[boxIndex][num] = true;

                if (backtrack(board, cell + 1)) {
                    return true;
                }

                // Undo choice (backtrack)
                board[r][c] = '.';
                rows[r][num] = cols[c][num] = boxes[boxIndex][num] = false;
            }
        }

        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        // Initialize state arrays with pre-filled digits on the board
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] != '.') {
                    int num = board[r][c] - '1';
                    int boxIndex = (r / 3) * 3 + (c / 3);
                    rows[r][num] = cols[c][num] = boxes[boxIndex][num] = true;
                }
            }
        }

        backtrack(board, 0);
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    vector<vector<char>> board = {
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

    sol.solveSudoku(board);

    cout << "Solved Sudoku Board:" << endl;
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            cout << board[r][c] << " ";
        }
        cout << endl;
    }

    return 0;
}
