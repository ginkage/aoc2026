#include "../lib.hpp"

int main() {
    string seed = "bvdhtkmq";
    long start = 100000000000000l + 1351, len = 16;
    for (int i = 0; i < len; i++) {
        long target = start + i - 1;
        while (target >= seed.size()) {
            long k = target - seed.size();
            long step = (sqrt(1 + 8 * k) - 1) / 2;
            long begin = step * (step + 1) / 2;
            target = 2 * step - (k - begin);
        }
        cout << seed[target];
    }
    cout << endl;
    return 0;
}

