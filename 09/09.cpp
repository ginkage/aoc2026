#include "../lib.hpp"

int m, n;
vector<string> grid;
vector<int> parent;
const char ud = '|', lr = '-', dr = 'F', dl = '7', ur = 'L', ul = 'J', dot = '.', block = '#';

int coord(int i, int j) {
    if (i < 0 || i >= m || j < 0 || j >= n)
        return m * n;
    return i * n + j;
}

char get(int i, int j) {
    if (i < 0 || i >= m || j < 0 || j >= n)
        return block;
    return grid[i][j];
}

int find(int x) {
    while (x != parent[x])
        x = parent[x] = parent[parent[x]];
    return x;
}

void join(int x, int y) {
    x = find(x);
    y = find(y);
    if (x != y)
        parent[y] = x;
}

bool has(set<char> &s, char c) {
    return s.find(c) != s.end();
}

void diff(set<char> &s, set<char> &d) {
    for (char c : d)
        s.erase(c);
}

int main() {
    string s;
    while (getline(cin, s))
        grid.push_back(s);
    m = grid.size();
    n = grid[0].size();

    parent.resize(m * n + 1);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) {
            int c = coord(i, j);
            parent[c] = c;
        }
    parent[m * n] = m * n;

    set<char> up { ud, ur, ul };
    set<char> down { ud, dr, dl };
    set<char> left { lr, dl, ul };
    set<char> right { lr, dr, ur };
    set<char> all { ud, lr, dr, dl, ur, ul };
    set<char> not_up = all, not_down = all, not_left = all, not_right = all;
    diff(not_up, up);
    diff(not_down, down);
    diff(not_left, left);
    diff(not_right, right);

    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                char c = grid[i][j];
                int t = coord(i, j), tu = coord(i - 1, j), td = coord(i + 1, j), tl = coord(i, j - 1), tr = coord(i, j + 1);

                if (c == dot) {
                    // Step 1: What MUST be?
                    set<char> opt = all;
                    char u = get(i - 1, j), d = get(i + 1, j), l = get(i, j - 1), r = get(i, j + 1);

                    if (has(down, u))  diff(opt, not_up);
                    else if (u != dot) diff(opt, up);

                    if (has(up, d))    diff(opt, not_down);
                    else if (d != dot) diff(opt, down);

                    if (has(right, l)) diff(opt, not_left);
                    else if (l != dot) diff(opt, left);

                    if (has(left, r))  diff(opt, not_right);
                    else if (r != dot) diff(opt, right);

                    if (opt.size() > 1) {
                        // Step 2: What MUST NOT be?
                        int pu = find(tu), pd = find(td), pl = find(tl), pr = find(tr);
                        if (pu == pd) opt.erase(ud);
                        if (pl == pr) opt.erase(lr);
                        if (pd == pr) opt.erase(dr);
                        if (pd == pl) opt.erase(dl);
                        if (pu == pr) opt.erase(ur);
                        if (pu == pl) opt.erase(ul);
                    }

                    if (opt.size() == 1) {
                        grid[i][j] = c = *opt.begin();
                        changed = true;
                    }
                }

                if (c != dot && c != block) {
                    if (has(up, c))    join(t, tu);
                    if (has(down, c))  join(t, td);
                    if (has(left, c))  join(t, tl);
                    if (has(right, c)) join(t, tr);
                }
            }
    }

    long result = 0;
    map<char, long> price = { { ud, 2 }, { lr, 3 }, { dr, 5 }, { dl, 7 }, { ur, 11 } , { ul, 13 } };
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            result += price[grid[i][j]] * (1 + i + 1000 * j);

    for (string &s : grid)
        cout << s << endl;
    cout << result << endl;
 
    return 0;
}

