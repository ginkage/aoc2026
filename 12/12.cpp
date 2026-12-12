#include "../lib.hpp"

enum side {
    s_left,
    s_top,
    s_right,
    s_bottom,
    s_none
};

struct layer_t {
    map<pair<side, side>, long> paths;
};

struct room_t {
    vector<string> recursive;
    vector<string> mundane;
    vector<layer_t> layers;
};

vec coord(side s, int m, int n) {
    switch (s) {
        case s_left:
            return vec(m / 2, 0);
        case s_top:
            return vec(0, n / 2);
        case s_right:
            return vec(m / 2, n - 1);
        case s_bottom:
            return vec(m - 1, n / 2);
    }
    return vec(-1, -1);
}

side at_side(vec v, int m, int n) {
    if (v[0] == m / 2 && v[1] == 0)
        return s_left;
    if (v[0] == 0 && v[1] == n / 2)
        return s_top;
    if (v[0] == m / 2 && v[1] == n - 1)
        return s_right;
    if (v[0] == m - 1 && v[1] == n / 2)
        return s_bottom;
    return s_none;
}

side oppose(side s) {
    switch (s) {
        case s_left:
            return s_right;
        case s_top:
            return s_bottom;
        case s_right:
            return s_left;
        case s_bottom:
            return s_top;
    }
    return s_none;
}

int di[] = { 0, -1, 0, 1 };
int dj[] = { -1, 0, 1, 0 };

struct step_t {
    v3 pos;
    long steps;
};

int main() {
    string s;
    smatch linematch;
    unordered_map<char, room_t> rooms;
    const regex linerex("Room \"(.*)\":");
    while (getline(cin, s)) {
        if (regex_match(s, linematch, linerex) && linematch.size() == 2) {
            room_t &room = rooms[linematch[1].str()[0]];
            getline(cin, s);
            while (getline(cin, s) && s.size() > 0)
                room.recursive.push_back(s);

            while (getline(cin, s) && s.size() > 0)
                room.mundane.push_back(s);

            getline(cin, s);
        }
    }

    auto cmp = [](const step_t &a, const step_t &b) { return a.steps > b.steps; };

    for (auto &r : rooms) {
        room_t &room = r.second;
        layer_t layer;
        vector<string> &grid = room.mundane;
        int m = grid.size(), n = grid[0].size();
        for (side from = s_left; from < s_none; from = (side)(from + 1)) {
            queue<vec> q;
            unordered_map<vec, long, VHash> visit;
            vec start = coord(from, m, n);
            visit[start] = 0;
            q.push(start);

            while (!q.empty()) {
                vec v = q.front();
                q.pop();
                long k = visit[v];
                side s = at_side(v, m, n);

                if (s != s_none && s != from)
                    layer.paths[make_pair(from, s)] = k;

                for (int t = 0; t < 4; t++) {
                    int i = v[0] + di[t], j = v[1] + dj[t];
                    vec p(i, j);
                    if (i >= 0 && j >= 0 && i < m && j < n &&
                            grid[i][j] != '#' && visit.find(p) == visit.end()) {
                        visit[p] = k + 1;
                        q.push(p);
                    }
                }
            }
        }
        room.layers.push_back(layer);
    }

    for (int l = 1; l <= 9; l++) {
        for (auto &r : rooms) {
            room_t &room = r.second;
            layer_t layer;
            vector<string> &grid = room.recursive;
            int m = grid.size(), n = grid[0].size();
            for (side from = s_left; from < s_none; from = (side)(from + 1)) {
                priority_queue<step_t, vector<step_t>, decltype(cmp)> q(cmp);
                unordered_set<v3, V3Hash> visit;
                vec st = coord(from, m, n);

                room_t &rec = rooms[grid[st[0]][st[1]]];
                for (auto &path : rec.layers[l - 1].paths)
                    if (path.first.first == from) {
                        v3 vs(st[0], st[1], path.first.second);
                        q.push({ vs, path.second });
                    }

                while (!q.empty()) {
                    step_t step = q.top();
                    q.pop();
                    v3 vs = step.pos;
                    long k = step.steps;
                    side s = at_side(vec(vs[0], vs[1]), m, n);
                    visit.insert(vs);

                    if (s != s_none && s != from && s == vs[2])
                        layer.paths[make_pair(from, s)] = k;

                    int dir = vs[2], op = oppose((side)dir);
                    int i = vs[0] + di[dir], j = vs[1] + dj[dir];
                    if (i >= 0 && j >= 0 && i < m && j < n) {
                        room_t &rec = rooms[grid[i][j]];
                        for (auto &path : rec.layers[l - 1].paths)
                            if (path.first.first == op) {
                                v3 ns(i, j, path.first.second);
                                if (visit.find(ns) == visit.end())
                                    q.push({ ns, k + path.second + 1 });
                            }
                    }
                }
            }
            room.layers.push_back(layer);
        }
    }

    cout << rooms['T'].layers[9].paths[make_pair(s_left, s_right)] << endl;

    return 0;
}

