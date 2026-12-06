#include "../lib.hpp"

int main() {
    string s;
    unordered_map<int, set<int>> edge;
    while (getline(cin, s)) {
        auto v = split_s(s, "-");
        int from = stol(v[0]);
        auto to = split_i(v[1], ",");
        for (int t : to) {
            edge[from].insert(t);
            edge[t].insert(from);
        }
    }

    int n = 0, corner = -1;
    for (auto &p : edge) {
        if (p.second.size() == 2)
            corner = p.first;
        if (p.second.size() == 3)
            n++;
    }

    n = n / 4 + 2;
    vector<vector<int>> grid(n, vector<int>(n, -1));
    grid[0][0] = corner;
    grid[0][1] = *edge[corner].begin();

    for (int i = 0; i < n - 1; i++) {
        int id = grid[i][0], right = grid[i][1];
        edge[id].erase(right);
        edge[right].erase(id);

        int down = *edge[id].begin();
        edge[id].erase(down);
        edge[down].erase(id);
        grid[i + 1][0] = down;

        for (int j = 1; j < n; j++) {
            int id = grid[i][j], left = grid[i + 1][j - 1];
            for (auto t : edge[id]) {
                auto &ss = edge[t];
                if (ss.find(left) != ss.end()) {
                    // This one has connection to the one on the left, so it should be below
                    grid[i + 1][j] = t;
                    edge[t].erase(id);
                    edge[id].erase(t);
                    break;
                }
            }
            if (i == 0 && j < n - 1) {
                int t = *edge[id].begin();
                grid[i][j + 1] = t;
                edge[id].erase(t);
                edge[t].erase(id);
            }
        }
    }
    cout << grid[n/2][n/2] << endl;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j] <= 3 || grid[i][j] == 2026)
                cout << grid[i][j] << ' ' << i << ' ' << j << endl;

    return 0;
}

