#include "../lib.hpp"

int find(string &s) {
    for (int len = 1; len <= s.size(); len++) {
        bool good = true;
        string pat(len, '?');
        for (int i = 0; i < s.size() && good; i++) {
            int j = i % len;
            if (pat[j] == '?')
                pat[j] = s[i];
            else if (s[i] != '?' && s[i] != pat[j])
                good = false;
        }

        if (good) {
            // cout << s << ' ' << pat << endl;
            return len;
        }
    }

    return -1;
}

int main() {
    string s, str;
    int result = 0;
    while (getline(cin, s)) {
        str += s;
        result += find(s);
    }

    cout << result << endl;
    cout << find(str) << endl;
    return 0;
}

