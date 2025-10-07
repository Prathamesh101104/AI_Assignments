#include <iostream>
#include <queue>
#include <unordered_set>
#include <vector>
#include <string>
#include <set>
#include <algorithm>

using namespace std;

const string goal = "123456780"; // Goal state where '0' is the blank space

// Function to check if the current state is the goal state
bool isGoal(const string& state) {
    return state == goal;
}

// Generate valid neighbors by sliding the blank (0)
vector<string> getNeighbors(const string& state) {
    vector<string> neighbors;
    int pos = state.find('0');
    int row = pos / 3;
    int col = pos % 3;

    vector<pair<int, int>> directions = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}  // Up, Down, Left, Right
    };

    for (const auto& dir : directions) {
        int newRow = row + dir.first;
        int newCol = col + dir.second;
        if (newRow >= 0 && newRow < 3 && newCol >= 0 && newCol < 3) {
            int newPos = newRow * 3 + newCol;
            string newState = state;
            swap(newState[pos], newState[newPos]);
            neighbors.push_back(newState);
        }
    }

    return neighbors;
}

// Check if a puzzle configuration is solvable
bool isSolvable(const string& puzzle) {
    int inversions = 0;
    for (int i = 0; i < 9; ++i) {
        if (puzzle[i] == '0') continue;
        for (int j = i + 1; j < 9; ++j) {
            if (puzzle[j] == '0') continue;
            if (puzzle[i] > puzzle[j]) inversions++;
        }
    }
    return inversions % 2 == 0;
}

// Solve the puzzle using BFS
void solvePuzzle(const string& start) {
    if (!isSolvable(start)) {
        cout << "This puzzle is not solvable.\n";
        return;
    }

    queue<pair<string, vector<string>>> q;
    unordered_set<string> visited;

    q.push({start, {start}});
    visited.insert(start);

    while (!q.empty()) {
        auto curr = q.front(); q.pop();
        string currState = curr.first;
        vector<string> path = curr.second;

        if (isGoal(currState)) {
            cout << "✅ Solution found in " << path.size() - 1 << " moves:\n";
            for (const auto& s : path) {
                for (int i = 0; i < 9; ++i) {
                    cout << s[i] << ' ';
                    if (i % 3 == 2) cout << '\n';
                }
                cout << "---\n";
            }
            return;
        }

        for (const auto& neighbor : getNeighbors(currState)) {
            if (visited.find(neighbor) == visited.end()) {
                vector<string> newPath = path;
                newPath.push_back(neighbor);
                q.push({neighbor, newPath});
                visited.insert(neighbor);
            }
        }
    }

    cout << "No solution found.\n";
}

// Validate the input format (must contain all digits 0-8 exactly once)
bool isValidInput(const string& input) {
    if (input.size() != 9) return false;
    set<char> digits(input.begin(), input.end());
    for (char c = '0'; c <= '8'; ++c) {
        if (digits.find(c) == digits.end()) return false;
    }
    return true;
}

// Main function
int main() {
    
    string start;
    cout << "Enter initial state as a 9-digit string (0 for blank): ";
    cin >> start;

    if (!isValidInput(start)) {
        cout << "❌ Invalid input! Please enter a string with digits 0–8 exactly once.\n";
        return 1;
    }

    solvePuzzle(start);
    return 0;
}
