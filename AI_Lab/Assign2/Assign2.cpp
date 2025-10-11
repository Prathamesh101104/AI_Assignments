// 2.  Implement constraint satisfaction problem. 
#include <bits/stdc++.h>
using namespace std;

vector<string> regions;
map<string, vector<string>> adjacency;
vector<string> colors;

// Check if assigning `color` to `region` is valid
bool isValid(map<string, string> &assignment, string region, string color) {
    for (auto neighbor : adjacency[region]) {
        if (assignment[neighbor] == color) {
            return false; // Neighbor has same color
        }
    }
    return true;
}

// Backtracking function
bool solveColoring(int index, map<string, string> &assignment) {
    if (index == regions.size()) {
        return true; // All regions assigned
    }

    string region = regions[index];
    for (auto color : colors) {
        if (isValid(assignment, region, color)) {
            assignment[region] = color;
            if (solveColoring(index + 1, assignment)) {
                return true;
            }
            assignment[region] = ""; // Backtrack
        }
    }
    return false;
}

int main() {
    int n, m;

    // Input regions
    cout << "Enter number of regions: ";
    cin >> n;
    regions.resize(n);
    cout << "Enter region names:\n";
    for (int i = 0; i < n; i++) {
        cin >> regions[i];
    }

    // Input colors (domain)
    cout << "Enter number of colors: ";
    cin >> m;
    colors.resize(m);
    cout << "Enter color names:\n";
    for (int i = 0; i < m; i++) {
        cin >> colors[i];
    }

    // Input adjacency list
    cout << "Enter adjacency list (neighbors for each region):\n";
    for (int i = 0; i < n; i++) {
        int k;
        cout << "Number of neighbors of " << regions[i] << ": ";
        cin >> k;
        cout << "Enter neighbors of " << regions[i] << ":\n";
        adjacency[regions[i]] = {};
        for (int j = 0; j < k; j++) {
            string neighbor;
            cin >> neighbor;
            adjacency[regions[i]].push_back(neighbor);
        }
    }

    map<string, string> assignment;
    for (auto &r : regions) {
        assignment[r] = "";
    }

    if (solveColoring(0, assignment)) {
        cout << "\nSolution found:\n";
        for (auto &r : regions) {
            cout << r << " -> " << assignment[r] << "\n";
        }
    } else {
        cout << "\nNo solution exists.\n";
    }

    return 0;
}
