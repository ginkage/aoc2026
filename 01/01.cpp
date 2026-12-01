#include "../lib.hpp"

int main() {
    long t;
    unordered_map<long, long> freq;
    while (cin >> t)
        freq[t]++;

    int n = freq.size();
    vector<pair<long, long>> vf(freq.begin(), freq.end());
    sort(vf.begin(), vf.end(), [](const auto &a, const auto &b) { return a.second < b.second; });
    cout << vf[n - 1].first * vf[n - 2].first * vf[n - 3].first << endl;
    cout << vf[0].first * vf[1].first * vf[2].first << endl;

    return 0;
}
