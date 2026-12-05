#include "../lib.hpp"

// [9] [*9] [/2] [1->9] [oct] [bksp]

static function<uint64_t(uint64_t)> sops[] = {
    [](uint64_t a) { return a * 10 + 9; },
    [](uint64_t a) { return a * 9; },
    [](uint64_t a) { return a / 2; },
    [](uint64_t a) {
        string s = to_string(a);
        replace(s.begin(), s.end(), '1', '9');
        return stoul(s);
    },
    [](uint64_t a) {
        int b = 0, c = 1;
        while (a) {
            b += (a % 8) * c;
            c *= 10;
            a /= 8;
        }
        return b;
    },
    [](uint64_t a) { return a / 10; },
};

// [*7] [*8] [bksp] [0->1] [1->9] [oct] [8] [/2] [9]

static function<uint64_t(uint64_t)> ops[] = {
    [](uint64_t a) { return a * 7; },
    [](uint64_t a) { return a * 8; },
    [](uint64_t a) { return a / 10; },
    [](uint64_t a) {
        string s = to_string(a);
        replace(s.begin(), s.end(), '0', '1');
        return stoul(s);
    },
    [](uint64_t a) {
        string s = to_string(a);
        replace(s.begin(), s.end(), '1', '9');
        return stoul(s);
    },
    [](uint64_t a) {
        int b = 0, c = 1;
        while (a) {
            b += (a % 8) * c;
            c *= 10;
            a /= 8;
        }
        return b;
    },
    [](uint64_t a) { return a * 10 + 8; },
    [](uint64_t a) { return a / 2; },
    [](uint64_t a) { return a * 10 + 9; },
};

int main() {
    unordered_set<uint64_t> num;
    queue<pair<uint64_t, int>> q;
    uint64_t result = 0, result2 = 0;

    num.insert(0);
    q.emplace(0, 0);
    while (!q.empty()) {
        auto p = q.front();
        q.pop();
        uint64_t a = p.first;
        int k = p.second;

        for (int i = 0; i < 9; i++) {
            int b = ops[i](a);
            if (b < 10000 && num.find(b) == num.end()) {
                num.insert(b);
                q.emplace(b, k + 1);
                if (k < 3)
                    result += b;
                result2 += b;
            }
        }
    }

    cout << result << ' ' << result2 << endl;

    return 0;
}

