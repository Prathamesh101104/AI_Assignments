// 5. Implement minmax algorithm for game playing.
#include <iostream>
#include <vector>
using namespace std;

#define PLAYER 'X'   // Maximizing player
#define OPPONENT 'O' // Minimizing player

// Print the board
void printBoard(vector<vector<char>>& board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            cout << board[i][j] << " ";
        cout << endl;
    }
}

// Evaluate the board
int evaluate(vector<vector<char>>& board) {
    // Rows
    for (int row = 0; row < 3; row++)
        if (board[row][0]==board[row][1] && board[row][1]==board[row][2]) {
            if (board[row][0]==PLAYER) return 10;
            else if (board[row][0]==OPPONENT) return -10;
        }

    // Columns
    for (int col = 0; col < 3; col++)
        if (board[0][col]==board[1][col] && board[1][col]==board[2][col]) {
            if (board[0][col]==PLAYER) return 10;
            else if (board[0][col]==OPPONENT) return -10;
        }

    // Diagonals
    if (board[0][0]==board[1][1] && board[1][1]==board[2][2]) {
        if (board[0][0]==PLAYER) return 10;
        else if (board[0][0]==OPPONENT) return -10;
    }
    if (board[0][2]==board[1][1] && board[1][1]==board[2][0]) {
        if (board[0][2]==PLAYER) return 10;
        else if (board[0][2]==OPPONENT) return -10;
    }

    return 0; // No winner
}

// Check if moves left
bool isMovesLeft(vector<vector<char>>& board) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j]=='_') return true;
    return false;
}

// Minimax with depth to ensure fastest win / slowest loss
int minimax(vector<vector<char>>& board, int depth, bool isMax) {
    int score = evaluate(board);

    if (score == 10) return score - depth;    // Max wins faster
    if (score == -10) return score + depth;   // Min wins slower
    if (!isMovesLeft(board)) return 0;        // Draw

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j]=='_') {
                    board[i][j] = PLAYER;
                    int val = minimax(board, depth+1, false);
                    board[i][j] = '_';
                    if (val > best || (val == best && depth < best)) best = val; // deterministic
                }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j]=='_') {
                    board[i][j] = OPPONENT;
                    int val = minimax(board, depth+1, true);
                    board[i][j] = '_';
                    if (val < best || (val == best && depth < best)) best = val; // deterministic
                }
        return best;
    }
}

// Find the best move
pair<int,int> findBestMove(vector<vector<char>>& board) {
    int bestVal = -1000;
    pair<int,int> bestMove = {-1,-1};

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j]=='_') {
                board[i][j] = PLAYER;
                int moveVal = minimax(board, 0, false);
                board[i][j] = '_';

                // Pick the move with higher score or faster win
                if (moveVal > bestVal) {
                    bestVal = moveVal;
                    bestMove = {i, j};
                }
            }
    return bestMove;
}

// Main function
int main() {
    vector<vector<char>> board = {
        {'X', 'O', 'X'},
        {'_', 'O', '_'},
        {'_', '_', '_'}
    };

    cout << "Current Board:\n";
    printBoard(board);

    pair<int,int> bestMove = findBestMove(board);
    cout << "The best move for X is: (" << bestMove.first << ", " << bestMove.second << ")\n";

    return 0;
}
