// 4. To Implement A* Algorithm for an application. 
#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>

using namespace std;

struct Node {
    int x, y;
    double g, h, f;
    Node* parent;

    Node(int x, int y, double g = 0, double h = 0, Node* parent = nullptr)
        : x(x), y(y), g(g), h(h), f(g + h), parent(parent) {}
};

// Heuristic: Manhattan distance
double heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Get valid 4-directional neighbors (up, down, left, right)
vector<pair<int, int>> get_neighbors(int x, int y, int rows, int cols) {
    vector<pair<int, int>> neighbors;
    int dirs[4][2] = {{1,0}, {-1,0}, {0,1}, {0,-1}};
    for (int i = 0; i < 4; i++) {
        int nx = x + dirs[i][0];
        int ny = y + dirs[i][1];
        if (nx >= 0 && ny >= 0 && nx < rows && ny < cols)
            neighbors.push_back(make_pair(nx, ny));
    }
    return neighbors;
}

vector<pair<int, int>> a_star(vector<vector<int>> &grid, pair<int,int> start, pair<int,int> goal) {
    int rows = grid.size();
    int cols = grid[0].size();

    struct cmp {
        bool operator()(Node* a, Node* b) { return a->f > b->f; }
    };

    priority_queue<Node*, vector<Node*>, cmp> openSet;
    vector<vector<bool>> closed(rows, vector<bool>(cols, false));

    Node* startNode = new Node(start.first, start.second, 0, heuristic(start.first, start.second, goal.first, goal.second));
    openSet.push(startNode);

    while (!openSet.empty()) {
        Node* current = openSet.top();
        openSet.pop();

        if (current->x == goal.first && current->y == goal.second) {
            // Construct path
            vector<pair<int,int>> path;
            while (current) {
                path.push_back(make_pair(current->x, current->y));
                current = current->parent;
            }
            reverse(path.begin(), path.end());
            return path;
        }

        closed[current->x][current->y] = true;

        vector<pair<int,int>> neighbors = get_neighbors(current->x, current->y, rows, cols);
        for (size_t i = 0; i < neighbors.size(); ++i) {
            int nx = neighbors[i].first;
            int ny = neighbors[i].second;

            if (grid[nx][ny] == 1 || closed[nx][ny]) continue; // Skip walls or visited nodes

            double g_new = current->g + 1;
            double h_new = heuristic(nx, ny, goal.first, goal.second);
            Node* neighbor = new Node(nx, ny, g_new, h_new, current);
            openSet.push(neighbor);
        }
    }

    return vector<pair<int,int>>(); // No path found
}

int main() {
    // 0 = free space, 1 = obstacle
    vector<vector<int>> grid = {
        {0, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };

    pair<int,int> start = make_pair(0, 0);
    pair<int,int> goal = make_pair(4, 4);

    vector<pair<int,int>> path = a_star(grid, start, goal);

    if (!path.empty()) {
        cout << "Path found:\n";
        for (size_t i = 0; i < path.size(); ++i)
            cout << "(" << path[i].first << ", " << path[i].second << ") ";
        cout << endl;
    } else {
        cout << "No path found!" << endl;
    }

    return 0;
}
