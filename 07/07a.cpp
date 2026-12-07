#include "../lib.hpp"

enum dir_type {
    at,
    from,
    between
};

struct dir {
    dir_type dt;
    int x, y, z;
};

unordered_map<int, vector<dir>> dirs;

vec find(int id) {
    for (dir &d : dirs[id])
        if (d.dt == at)
            return vec(d.x, d.y);
        else if (d.dt == from)
            return find(d.z) + vec(d.x, d.y);
        else if (d.dt == between)
            return (find(d.x) + find(d.y)) / 2;

    return vec(0, 0);
}

int main() {
    string s;
    smatch linematch;
    const regex linerex1("(.*) is at (\\d+),(\\d+)");
    const regex linerex2("(.*) is (.*),(.*) from (.*)");
    const regex linerex3("(.*) is between (.*) and (.*)");
    while (getline(cin, s)) {
        if (regex_match(s, linematch, linerex1) && linematch.size() == 4) {
            int id = remap(linematch[1].str());
            int x = stol(linematch[2].str()), y = stol(linematch[3].str());
            dirs[id].push_back({ at, x, y, 0 });
        }
        else if (regex_match(s, linematch, linerex2) && linematch.size() == 5) {
            int id = remap(linematch[1].str());
            int x = stol(linematch[2].str()), y = stol(linematch[3].str());
            int z = remap(linematch[4].str());
            dirs[id].push_back({ from, x, y, z });
        }
        else if (regex_match(s, linematch, linerex3) && linematch.size() == 4) {
            int id = remap(linematch[1].str());
            int x = remap(linematch[2].str());
            int y = remap(linematch[3].str());
            dirs[id].push_back({ between, x, y, 0 });
        }
    }

    vec result = find(remap("SHOVEL"));
    cout << result[0] << ',' << result[1] << endl;

    return 0;
}

