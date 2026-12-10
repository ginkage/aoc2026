#include "../lib.hpp"

int di[] = { 0, 1, 0, -1 };
int dj[] = { 1, 0, -1, 0 };

static inline __int128 pack(vector<vec> &vv, __int128 b) {
    __int128 res = 0;
    for (vec &v : vv) {
        res = (res << b) | (__int128)v[0];
        res = (res << b) | (__int128)v[1];
    }
    return res;
}

static inline void unpack(vector<vec> &vv, __int128 s, __int128 b) {
    int n = vv.size(), m = (1 << b) - 1;
    while (n--) {
        vv[n][1] = s & m;
        s >>= b;
        vv[n][0] = s & m;
        s >>= b;
    }
}

long solve(vector<string> &grid) {
    int m = grid.size(), n = grid[0].size();

    vector<vec> start, goal;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j] == '@')
                start.emplace_back(i, j);
            else if (grid[i][j] == 'S')
                goal.emplace_back(i, j);

    int vn = start.size();
    vector<vec> pos(vn), tmp(vn);

    int mx = 0;
    for (int k = 0; k < vn; k++)
        mx = max(mx, max(goal[k][0] - start[k][0], goal[k][1] - start[k][1]));

    int bits = 0;
    while (mx > 0) {
        mx >>= 1;
        bits++;
    }

    unordered_map<__int128, int> visit;
    queue<__int128> q;

    visit[0] = 0;
    q.push(0);

    long steps = 0;
    while (!q.empty()) {
        __int128 s = q.front();
        q.pop();

        unpack(pos, s, bits);
        long st = visit[s];
        for (int k = 0; k < vn; k++)
            pos[k] += start[k];

        for (int t = 0; t < 4; t++) {
            bool all = true;
            for (int k = 0; k < vn; k++) {
                int ii = pos[k][0] + di[t], jj = pos[k][1] + dj[t];
                if (grid[ii][jj] == '#')
                    tmp[k] = pos[k];
                else
                    tmp[k] = vec(ii, jj);
                if (grid[tmp[k][0]][tmp[k][1]] != 'S')
                    all = false;
                tmp[k] -= start[k];
            }

            if (all)
                return st + 1;

            __int128 p = pack(tmp, bits);
            if (visit.find(p) == visit.end()) {
                visit[p] = st + 1;
                q.push(p);
            }
        }
    }

    return -1;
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

