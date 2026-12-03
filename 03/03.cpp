#include "../lib.hpp"

int main() {
    string s;
    vector<string> grid;
    while (getline(cin, s))
        grid.push_back(s);

    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> v(m);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j] == '#')
                v[i].push_back(j);

    int result = 0, result2 = 0;
    for (int i = 0; i < m; i++)
        for (int j : v[i])
            for (int y = i; y < m; y++) {
                int dy = y - i; // >= 0
                for (auto k = upper_bound(v[y].begin(), v[y].end(), j); k < v[y].end(); k++) {
                    int x = *k, dx = x - j; // > 0
                    int x1 = j - dy, y1 = i + dx, x2 = x - dy, y2 = y + dx;
                    if (x1 >= 0 && y2 < m && grid[y1][x1] == '#' && grid[y2][x2] == '#') {
                        if (dy == 0)
                            result++;
                        result2++;
                    }
                }
            }
    cout << result << ' ' << result2 << endl;

    return 0;
}
