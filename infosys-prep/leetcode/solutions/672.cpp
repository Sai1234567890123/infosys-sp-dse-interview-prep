// LC 672 Bulb Switcher II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int flipLights(int n, int presses) {
        // Each button's effect repeats every 6 bulbs, so the first min(n, 6) bulbs decide the state.
        // Pressing a button twice cancels, so only the SET of buttons pressed an odd number of times matters.
        int m = min(n, 6);
        set<int> states;
        for (int sub = 0; sub < 16; sub++) {
            int c = __builtin_popcount(sub);
            // c odd-pressed buttons need c presses; the rest are spent in cancelling pairs
            if (c > presses || (presses - c) % 2 != 0) continue;
            int st = 0;
            for (int i = 1; i <= m; i++) {
                int on = 1;
                if (sub & 1) on ^= 1;                    // button 1: all bulbs
                if ((sub & 2) && i % 2 == 0) on ^= 1;    // button 2: even labels
                if ((sub & 4) && i % 2 == 1) on ^= 1;    // button 3: odd labels
                if ((sub & 8) && i % 3 == 1) on ^= 1;    // button 4: labels 3k+1
                st = st * 2 + on;
            }
            states.insert(st);
        }
        return states.size();
    }
};
// ---- tests ----
int brute(int n, int p) {
    set<vector<int>> cur{vector<int>(n, 1)};
    for (int s = 0; s < p; s++) {
        set<vector<int>> nxt;
        for (auto v : cur) for (int b = 0; b < 4; b++) {
            auto w = v;
            for (int i = 1; i <= n; i++) {
                bool f = (b == 0) || (b == 1 && i % 2 == 0) || (b == 2 && i % 2 == 1) || (b == 3 && i % 3 == 1);
                if (f) w[i - 1] ^= 1;
            }
            nxt.insert(w);
        }
        cur = nxt;
    }
    return cur.size();
}
int main() {
    bool ok = true;
    auto chk = [&](int n, int p, int want, const char* tag) {
        int r = Solution().flipLights(n, p);
        if (r != want) { ok = false; cout << "FAIL 672 " << tag << " n=" << n << " p=" << p << " got " << r << " want " << want << "\n"; }
    };
    chk(1, 1, 2, "ex1");
    chk(2, 1, 3, "ex2");
    chk(3, 1, 4, "ex3");
    for (int n = 1; n <= 9; n++) for (int p = 0; p <= 6; p++) chk(n, p, brute(n, p), "brute");
    chk(1000, 1000, 8, "big");
    cout << (ok ? "OK 672" : "FAIL 672") << "\n";
}
