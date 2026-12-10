#include "../lib.hpp"

int di[] = { 0, 1, 0, -1 };
int dj[] = { 1, 0, -1, 0 };

long solve(vector<string> &grid) {
    int m = grid.size(), n = grid[0].size();

    vector<vec> start;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j] == '@')
                start.emplace_back(i, j);

    long steps = 0;
    for (vec &st: start) {
        unordered_map<vec, int, VHash> visit;
        queue<vec> q;
        visit[st] = 0;
        q.push(st);

        while (!q.empty()) {
            vec pos = q.front();
            q.pop();

            int i = pos[0], j = pos[1], k = visit[pos];
            for (int t = 0; t < 4; t++) {
                int ii = i + di[t], jj = j + dj[t];
                vec p(ii, jj);
                if (grid[ii][jj] != '#' && visit.find(p) == visit.end()) {
                    if (grid[ii][jj] == 'S') {
                        steps += k + 1;
                        q = queue<vec>();
                        break;
                    }
                    visit[p] = k + 1;
                    q.push(p);
                }
            }
        }
    }

    return steps;
}

int main() {
    string s;
    long result = 1;
    vector<string> grid;
    while (getline(cin, s))
        if (s.size() > 0)
            grid.push_back(s);
        else {
            result *= solve(grid);
            grid.clear();
        }

    result *= solve(grid);
    cout << result << endl;

    return 0;
}

