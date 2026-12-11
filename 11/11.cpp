#include "../lib.hpp"

struct op_t {
    bool is_add, is_cond, is_less;
    long b, c;
};

int main() {
    string s;
    smatch linematch;
    vector<op_t> ops;
    const regex linerex1("acc = acc \\+ (.*) if acc (.) (.*)");
    const regex linerex2("acc = (.*) - acc if acc (.) (.*)");
    const regex linerex3("acc = acc \\+ (.*)");
    const regex linerex4("acc = (.*) - acc");
    while (getline(cin, s)) {
        if (regex_match(s, linematch, linerex1) && linematch.size() == 4) {
            long b = stol(linematch[1].str());
            bool is_less = linematch[2].str()[0] == '<';
            long c = stol(linematch[3].str());
            ops.push_back({ true, true, is_less, b, c });
        }
        else if (regex_match(s, linematch, linerex2) && linematch.size() == 4) {
            long b = stol(linematch[1].str());
            bool is_less = linematch[2].str()[0] == '<';
            long c = stol(linematch[3].str());
            ops.push_back({ false, true, is_less, b, c });
        }
        else if (regex_match(s, linematch, linerex3) && linematch.size() == 2) {
            long b = stol(linematch[1].str());
            ops.push_back({ true, false, false, b, 0 });
        }
        else if (regex_match(s, linematch, linerex4) && linematch.size() == 2) {
            long b = stol(linematch[1].str());
            ops.push_back({ false, false, false, b, 0 });
        }
    }

    long acc = 2026;
    for (op_t op : ops)
        if (!op.is_cond || (op.is_less ? acc < op.c : acc > op.c)) {
            if (op.is_add)
                acc += op.b;
            else
                acc = op.b - acc;
        }
    cout << acc << endl;

    set<pair<long, long>> ids { { 2026, 2026 } };
    for (int i = ops.size() - 1; i >= 0; i--) {
        set<pair<long, long>> next;
        op_t op = ops[i];

        for (auto p : ids) {
            long l = p.first, r = p.second;
            long new_l = op.is_add ? (l - op.b) : (op.b - r);
            long new_r = op.is_add ? (r - op.b) : (op.b - l);

            if (op.is_cond) {
                if (op.is_less) {
                    // We need new values < C, old values >= C
                    new_r = min(new_r, op.c - 1);
                    l = max(l, op.c);
                }
                else {
                    // We need new values > C, old values <= C
                    new_l = max(new_l, op.c + 1);
                    r = min(r, op.c);
                }
                if (l <= r)
                    next.emplace(l, r);
                if (new_l <= new_r)
                    next.emplace(new_l, new_r);
            }
            else
                next.emplace(new_l, new_r);
        }

        ids.clear();
        auto last = *next.begin();
        for (auto &p : next)
            if (last.second + 1 >= p.first)
                last.second = max(last.second, p.second);
            else {
                ids.insert(last);
                last = p;
            }
        ids.insert(last);
    }

    long result = 0;
    for (auto &p : ids)
        result += p.second - p.first + 1;
    cout << result << endl;

    return 0;
}

