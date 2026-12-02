#include "../lib.hpp"

int main() {
    string tmp = "roygbvroygbv";
    string s;
    unordered_map<long, long> freq;
    while (getline(cin, s)) {
        int result = 0;
        int state = 0;
        unordered_map<char, int> freq;
        for (char c : s) {
            freq[c]++;
            int next = tmp.find(c, state + 1);
            result += next - state;
            state = next % 6;
        }

        int result2 = 0;
        state = 0;
        while (!freq.empty()) {
            int mx = 0, next = 0;
            pair<char, int> f;
            for (auto &p : freq) {
                int nx = tmp.find(p.first, state + 1);
                int dst = nx - state;
                if (mx < dst) {
                    mx = dst;
                    next = nx % 6;
                    f = p;
                }
            }

            result2 += mx + (f.second - 1) * 6;
            freq.erase(f.first);
            state = next;
        }

        cout << result << ' ' << result2 << endl;
    }

    return 0;
}
