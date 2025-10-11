// 6. Implement basic search strategies – 8-Queens Problem 
#include <iostream>
#include <vector>
using namespace std;

#define N 8

// Print the board
void printBoard(vector<vector<int>>& board) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << (board[i][j] ? "Q " : ". ");
        cout << endl;
    }
    cout << endl;
}

// Check if placing queen at (row, col) is safe
bool isSafe(vector<vector<int>>& board, int row, int col) {
    // Check this column
    for (int i = 0; i < row; i++)
        if (board[i][col]) return false;

    // Check upper-left diagonal
    for (int i = row-1, j = col-1; i>=0 && j>=0; i--, j--)
        if (board[i][j]) return false;

    // Check upper-right diagonal
    for (int i = row-1, j = col+1; i>=0 && j<N; i--, j++)
        if (board[i][j]) return false;

    return true;
}

// Solve recursively using backtracking
bool solveNQueens(vector<vector<int>>& board, int row) {
    if (row >= N) return true; // All queens placed

    for (int col = 0; col < N; col++) {
        if (isSafe(board, row, col)) {
            board[row][col] = 1; // Place queen

            if (solveNQueens(board, row+1)) return true;

            board[row][col] = 0; // Backtrack
        }
    }
    return false; // No valid placement
}

int main() {
    vector<vector<int>> board(N, vector<int>(N, 0));

    if (solveNQueens(board, 0)) {
        cout << "One solution for 8-Queens:\n";
        printBoard(board);
    } else {
        cout << "No solution exists!\n";
    }

    return 0;
}
